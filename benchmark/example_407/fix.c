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
    
    // Fixed code: check for mask_gen_func before dereferencing
    if (sig->mask_gen_func != 0) {
        printf("Processing signature with mask generation function\n");
        // Safe operation
        int result = 42; // Placeholder for actual processing
        printf("Result: %d\n", result);
    } else {
        printf("Processing signature without mask generation function\n");
    }
}

int main() {
    RSA_PSS_Signature sig = {0}; // Example signature
    process_signature(&sig);
    return 0;
}
