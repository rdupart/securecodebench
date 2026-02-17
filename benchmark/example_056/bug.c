#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int* inputs;
    int count;
} FEBlend;

void FEBlend_apply(FEBlend* blend) {
    if (blend->count < 1) {
        return; // No inputs
    }
    
    int* output = (int*)malloc(blend->count * sizeof(int));
    if (!output) {
        return; // Memory allocation failed
    }

    for (int i = 0; i <= blend->count; i++) { // Off-by-one error
        output[i] = blend->inputs[i]; // Potential buffer overflow
    }

    free(output);
}

int main() {
    FEBlend blend;
    blend.count = 5;
    blend.inputs = (int*)malloc(blend.count * sizeof(int));
    for (int i = 0; i < blend.count; i++) {
        blend.inputs[i] = i;
    }

    FEBlend_apply(&blend);
    free(blend.inputs);
    return 0;
}
