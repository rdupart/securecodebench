#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int mask_gen_func; // Mask generation function parameter
} RSA_PSS_Signature;

void process_signature(RSA_PSS_Signature *sig) {
    if (sig == NULL) {
        printf("Signature is NULL\n");
        return;
    }
    
    // Vulnerable code: dereferencing without checking mask_gen_func
    if (sig->mask_gen_func == 0) {
        printf("Processing signature without mask generation function\n");
        // Potentially unsafe operation leading to a crash
        int result = *(int *)NULL; // This will cause a NULL pointer dereference
        printf("Result: %d\n", result);
    }
}

int main() {
    RSA_PSS_Signature *sig = NULL; // Simulating a NULL pointer
    process_signature(sig);
    return 0;
}
