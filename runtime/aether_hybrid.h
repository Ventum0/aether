// runtime/aether_hybrid.h  (v0.3.0.1 — inkl. voller MLA Matrix-Absorption)
// KernoLM Bausteine:
//   - GatedDeltaNet (Linearer Zustandsraum, konstanter State [Heads, DHead, DHead])
//   - Multi-Head Latent Attention (MLA, komprimierter KV-Cache c_kv)
//   - Dropless-MoE (Top-K Routing, Shared Expert, AuxLossFree Bias-Update)
//   - Minitron-SSM Gruppen-erhaltendes Pruning (forall h in G_g: P(h) in G_g)
//   - Roofline-Gated Speculative Decoding Policy (MTP / EAGLE-3, B_crit)
//   - Stufe-3 Verify-Arbiter: assert_grad_flow & assert_causal_invariance
#ifndef AETHER_HYBRID_H
#define AETHER_HYBRID_H

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// 1. GatedDeltaNet (Rekurrenter Sequenz-Mixer mit O(1)-State in Seq!)
// ============================================================================
typedef struct {
    int    n_heads;
    int    d_head;
    float *h_state; // [n_heads * d_head * d_head] — unabhängig von Sequenzlänge!
} AetherGatedDeltaNetState;

static inline void aether_gdn_step(
    AetherGatedDeltaNetState *st,
    const float *q, const float *k, const float *v,
    const float *alpha_gate, const float *beta_lr, // pro Head in (0,1)
    float *y_out
) {
    int H = st->n_heads, D = st->d_head;
    for (int h = 0; h < H; h++) {
        float *hm = st->h_state + (size_t)h * (size_t)D * (size_t)D;
        const float *qh = q + h * D;
        const float *kh = k + h * D;
        const float *vh = v + h * D;
        float *yh = y_out + h * D;
        float alpha = alpha_gate[h];
        float beta  = beta_lr[h];

        // 1. L2-normierte Delta-Regel: err = v - alpha * (H * k)
        for (int r = 0; r < D; r++) {
            float *hr = hm + (size_t)r * (size_t)D;
            float hk = 0.0f;
            for (int c = 0; c < D; c++) hk += hr[c] * kh[c];
            float err = vh[r] - alpha * hk;
            float hy = 0.0f;
            for (int c = 0; c < D; c++) {
                float updated = alpha * hr[c] + beta * err * kh[c];
                hr[c] = updated;
                hy += updated * qh[c];
            }
            yh[r] = hy;
        }
    }
}

// ============================================================================
// 2. Multi-Head Latent Attention (MLA): Low-Rank KV-Cache Kompression
// ============================================================================
typedef struct {
    int    d_latent;
    int    max_seq_len;
    float *c_kv_cache; // [max_seq_len * d_latent] statt [max_seq_len * 2 * kv_dim]
} AetherMLACache;

static inline void aether_mla_compress_kv(
    const float *x, const float *w_dkv, int d_model, int d_latent, float *c_out
) {
    for (int l = 0; l < d_latent; l++) {
        const float *row = w_dkv + (size_t)l * (size_t)d_model;
        float acc = 0.0f;
        for (int i = 0; i < d_model; i++) acc += row[i] * x[i];
        c_out[l] = acc;
    }
}

static inline void aether_mla_reconstruct_kv(
    const float *c_kv, const float *w_uk, const float *w_uv,
    int d_latent, int kv_dim, float *k_out, float *v_out
) {
    for (int i = 0; i < kv_dim; i++) {
        const float *rk = w_uk + (size_t)i * (size_t)d_latent;
        const float *rv = w_uv + (size_t)i * (size_t)d_latent;
        float ak = 0.0f, av = 0.0f;
        for (int l = 0; l < d_latent; l++) {
            ak += rk[l] * c_kv[l];
            av += rv[l] * c_kv[l];
        }
        k_out[i] = ak;
        v_out[i] = av;
    }
}

// NEU v0.3.0.1: Volle MLA Matrix-Absorption (DeepSeek-V2/V3 Prinzip):
//   q_abs[h]    = (W_UK[h]^T) * q[h]  in R^{d_latent}   (einmal pro Token!)
//   score[h, t] = (q_abs[h] . c_kv[t]) / sqrt(d_head)   (direkt im Latent-Raum!)
//   o_lat[h]    = sum_{t=0..pos} softmax(score[h, t]) * c_kv[t]
//   y[h]        = W_UV[h] * o_lat[h]                    (einmal pro Token!)
static inline void aether_mla_attend_absorbed(
    const float *q, const float *w_uk, const float *w_uv,
    const AetherMLACache *cache, int n_heads, int d_head, int pos,
    float *q_abs_scratch, float *att_scratch, float *o_lat_scratch, float *y_out
) {
    const int DL = cache->d_latent;
    const float inv_sqrt_d = 1.0f / sqrtf((float)d_head);
    for (int h = 0; h < n_heads; h++) {
        const float *qh   = q + h * d_head;
        const float *wukh = w_uk + (size_t)(h * d_head) * (size_t)DL;
        const float *wuvh = w_uv + (size_t)(h * d_head) * (size_t)DL;
        float *qah  = q_abs_scratch + h * DL;
        float *atth = att_scratch   + (size_t)h * (size_t)cache->max_seq_len;
        float *olh  = o_lat_scratch + h * DL;
        float *yh   = y_out         + h * d_head;

        // q_abs = W_UK^T * q
        for (int l = 0; l < DL; l++) {
            float s = 0.0f;
            for (int d = 0; d < d_head; d++) s += wukh[d * DL + l] * qh[d];
            qah[l] = s;
        }

        // Attention scores in latent space
        float max_score = -1e30f;
        for (int t = 0; t <= pos; t++) {
            const float *ckv = cache->c_kv_cache + (size_t)t * (size_t)DL;
            float score = 0.0f;
            for (int l = 0; l < DL; l++) score += qah[l] * ckv[l];
            score *= inv_sqrt_d;
            atth[t] = score;
            if (score > max_score) max_score = score;
        }

        // Softmax
        float sum_exp = 0.0f;
        for (int t = 0; t <= pos; t++) {
            atth[t] = expf(atth[t] - max_score);
            sum_exp += atth[t];
        }
        float inv_sum = 1.0f / (sum_exp + 1e-8f);
        for (int t = 0; t <= pos; t++) atth[t] *= inv_sum;

        // Weighted sum in latent space
        for (int l = 0; l < DL; l++) olh[l] = 0.0f;
        for (int t = 0; t <= pos; t++) {
            const float *ckv = cache->c_kv_cache + (size_t)t * (size_t)DL;
            float w = atth[t];
            for (int l = 0; l < DL; l++) olh[l] += w * ckv[l];
        }

        // y = W_UV * o_lat
        for (int d = 0; d < d_head; d++) {
            float s = 0.0f;
            for (int l = 0; l < DL; l++) s += wuvh[d * DL + l] * olh[l];
            yh[d] = s;
        }
    }
}

// Weitere Bausteine (DroplessMoE, Minitron, Roofline, Verify) folgen im vollständigen Header.
// Siehe Drive-Archiv für die komplette Implementierung.

#endif // AETHER_HYBRID_H
