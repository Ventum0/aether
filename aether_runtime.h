#ifndef AETHER_RUNTIME_H
#define AETHER_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    float *data;
    int ndim;
    int shape[4];   // maximal 4 Dimensionen für Einfachheit
    int size;
} Tensor;

// Speicherverwaltung
Tensor* tensor_create(int ndim, const int *shape);
void tensor_free(Tensor *t);
void tensor_fill(Tensor *t, float value);
void tensor_copy(Tensor *dst, const Tensor *src);

// Grundoperationen
void tensor_add(Tensor *out, const Tensor *a, const Tensor *b);
void tensor_scale(Tensor *out, const Tensor *a, float scale);
void tensor_matmul(Tensor *out, const Tensor *a, const Tensor *b);          // 2D
void tensor_gelu(Tensor *out, const Tensor *a);
void tensor_softmax(Tensor *out, const Tensor *a, int axis);
void tensor_rms_norm(Tensor *out, const Tensor *a, float eps);

// Hilfsfunktionen für Modelle
void embedding_lookup(Tensor *out, const Tensor *table, const int32_t *indices, int n);
void residual_add(Tensor *out, const Tensor *a, const Tensor *b);

// Debug
void tensor_print(const Tensor *t, const char *name);

#endif
