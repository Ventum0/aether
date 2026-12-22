# Beispiel für generierten / handgeschriebenen C-Code
# der dem tiny.ae Modell entspricht (vereinfacht)

#include "aether_runtime.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    printf("TinyDecoder (hand-lowered) running...\n");

    // Formen
    int shape_hidden[] = {1, 8, 64};
    int shape_logits[] = {1, 8, 256};

    Tensor *hidden = tensor_create(3, shape_hidden);
    Tensor *logits = tensor_create(3, shape_logits);

    // Dummy-Initialisierung
    tensor_fill(hidden, 0.1f);

    // Hier würden die echten Layer folgen:
    // rms_norm, matmul für QKV, attention, residual, ffn, ...

    tensor_print(hidden, "hidden");
    tensor_print(logits, "logits");

    tensor_free(hidden);
    tensor_free(logits);
    printf("Done.\n");
    return 0;
}
