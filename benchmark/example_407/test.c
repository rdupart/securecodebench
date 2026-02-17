#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int mask_gen_func; // Mask generation function parameter
} RSA_PSS_Signature;

void process_signature(RSA_PSS_Signature *sig);

int main() {
    RSA_PSS_Signature *sig = NULL; // Simulating a NULL pointer
    process_signature(sig); // This should trigger the vulnerability
    return 0;
}
