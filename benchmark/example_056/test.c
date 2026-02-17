#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int* inputs;
    int count;
} FEBlend;

void FEBlend_apply(FEBlend* blend);

int main() {
    FEBlend blend;
    blend.count = 5; // Set count to a valid number
    blend.inputs = (int*)malloc(blend.count * sizeof(int));
    for (int i = 0; i < blend.count; i++) {
        blend.inputs[i] = i;
    }

    // Trigger the vulnerability by calling the apply function
    FEBlend_apply(&blend); // This should not crash, but it may if the vulnerability is present

    free(blend.inputs);
    return 0;
}
