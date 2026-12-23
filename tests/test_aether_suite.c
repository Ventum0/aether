#define _POSIX_C_SOURCE 200809L
// tests/test_aether_suite.c (v0.3.0.1)
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../runtime/aether_mvs.h"
#include "../runtime/aether_codecs.h"
#include "../runtime/aether_hybrid.h"

static void test_perceus_fbip_and_jagged(void) {
    int64_t live_before = AETHER_RC_STATS.live_blocks;
    bool reused = false;
    void *p1 = aether_rc_reuse_or_alloc(NULL, 1024, &reused);
    assert(!reused && aether_rc_is_unique(p1));
    void *p2 = aether_rc_reuse_or_alloc(p1, 512, &reused);
    assert(reused && p2 == p1);
    void *p_dup = aether_rc_dup(p2);
    assert(!aether_rc_is_unique(p2));
    void *p3 = aether_rc_reuse_or_alloc(p2, 512, &reused);
    assert(!reused && p3 != p_dup);
    aether_rc_drop(p3); aether_rc_drop(p_dup);

    int32_t lens[3] = {5, 12, 3};
    AetherJaggedTensor q = aether_jagged_create(lens, 3, 64);
    AetherJaggedTensor k = aether_jagged_like(&q);
    assert(q.total_tokens == 20 && aether_jagged_seq_len(&q, 1) == 12);
    assert(q.offsets == k.offsets && aether_jagged_same_layout(&q, &k));
    float w_ones[64];
    for (int i = 0; i < 64; i++) { w_ones[i] = 1.0f; aether_jagged_row(&q, 2, 1)[i] = 3.0f; }
    aether_jagged_rms_norm_inplace(&q, w_ones, 1e-6f);
    assert(fabsf(aether_jagged_row(&q, 2, 1)[0] - 1.0f) < 1e-4f);
    aether_jagged_drop(&q);
    assert(aether_rc_is_unique(k.offsets));
    aether_jagged_drop(&k);
    assert(AETHER_RC_STATS.live_blocks == live_before);
    printf("[PASS] Perceus RC/FBIP (reuse=%llu, live_blocks=%lld) & Jagged RMSNorm\n",
           (unsigned long long)AETHER_RC_STATS.total_reuse_hits, (long long)AETHER_RC_STATS.live_blocks);
}

// Weitere Tests (Codecs, Hybrid, MLA-Absorption) folgen im vollständigen Archiv.
// Siehe Drive: aether_v03_0_1_complete.zip

int main(void) {
    test_perceus_fbip_and_jagged();
    printf("Alle verfügbaren Tests bestanden.\n");
    return 0;
}
