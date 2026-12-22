#include "aether_runtime.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

static int product(const int *shape, int ndim) {
    int p = 1;
    for (int i = 0; i < ndim; i++) p *= shape[i];
    return p;
}

Tensor* tensor_create(int ndim, const int *shape) {
    Tensor *t = malloc(sizeof(Tensor));
    t->ndim = ndim;
    memcpy(t->shape, shape, ndim * sizeof(int));
    t->size = product(shape, ndim);
    t->data = calloc(t->size, sizeof(float));
    return t;
}

void tensor_free(Tensor *t) {
    if (!t) return;
    free(t->data);
    free(t);
}

void tensor_fill(Tensor *t, float value) {
    for (int i = 0; i < t->size; i++) t->data[i] = value;
}

void tensor_copy(Tensor *dst, const Tensor *src) {
    memcpy(dst->data, src->data, src->size * sizeof(float));
}

void tensor_add(Tensor *out, const Tensor *a, const Tensor *b) {
    for (int i = 0; i < out->size; i++)
        out->data[i] = a->data[i] + b->data[i];
}

void tensor_scale(Tensor *out, const Tensor *a, float scale) {
    for (int i = 0; i < out->size; i++)
        out->data[i] = a->data[i] * scale;
}

// Einfache 2D-Matmul: (M,K) x (K,N) -> (M,N)
void tensor_matmul(Tensor *out, const Tensor *a, const Tensor *b) {
    int M = a->shape[0];
    int K = a->shape[1];
    int N = b->shape[1];
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            float sum = 0.0f;
            for (int k = 0; k < K; k++)
                sum += a->data[i*K + k] * b->data[k*N + j];
            out->data[i*N + j] = sum;
        }
    }
}

void tensor_gelu(Tensor *out, const Tensor *a) {
    for (int i = 0; i < a->size; i++) {
        float x = a->data[i];
        // Approximation
        float cdf = 0.5f * (1.0f + tanhf(0.79788456f * (x + 0.044715f * x * x * x)));
        out->data[i] = x * cdf;
    }
}

void tensor_softmax(Tensor *out, const Tensor *a, int axis) {
    // Nur für letzte Dimension implementiert (typisch für Attention)
    int outer = 1;
    int inner = a->shape[a->ndim - 1];
    for (int i = 0; i < a->ndim - 1; i++) outer *= a->shape[i];

    for (int o = 0; o < outer; o++) {
        float maxv = -1e30f;
        float *base = a->data + o * inner;
        for (int i = 0; i < inner; i++) if (base[i] > maxv) maxv = base[i];
        float sum = 0.0f;
        for (int i = 0; i < inner; i++) {
            out->data[o*inner + i] = expf(base[i] - maxv);
            sum += out->data[o*inner + i];
        }
        for (int i = 0; i < inner; i++)
            out->data[o*inner + i] /= sum;
    }
}

void tensor_rms_norm(Tensor *out, const Tensor *a, float eps) {
    int last = a->shape[a->ndim - 1];
    int outer = a->size / last;
    for (int o = 0; o < outer; o++) {
        float ss = 0.0f;
        float *base = a->data + o * last;
        for (int i = 0; i < last; i++) ss += base[i] * base[i];
        float scale = 1.0f / sqrtf(ss / last + eps);
        for (int i = 0; i < last; i++)
            out->data[o*last + i] = base[i] * scale;
    }
}

void embedding_lookup(Tensor *out, const Tensor *table, const int32_t *indices, int n) {
    int dim = table->shape[1];
    for (int i = 0; i < n; i++) {
        int idx = indices[i];
        memcpy(out->data + i * dim, table->data + idx * dim, dim * sizeof(float));
    }
}

void residual_add(Tensor *out, const Tensor *a, const Tensor *b) {
    tensor_add(out, a, b);
}

void tensor_print(const Tensor *t, const char *name) {
    printf("%s shape=(", name);
    for (int i = 0; i < t->ndim; i++) {
        printf("%d%s", t->shape[i], i+1 < t->ndim ? "," : "");
    }
    printf(") data[0..3]=");
    for (int i = 0; i < 4 && i < t->size; i++) printf(" %.4f", t->data[i]);
    printf("\n");
}
