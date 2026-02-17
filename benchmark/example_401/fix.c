#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void process_certificate_list(int num_certificates) {
    // Check for potential underflow
    if (num_certificates < 0) {
        printf("Invalid number of certificates: %d\n", num_certificates);
        return;
    }

    // Ensure that total_size won't overflow
    if (num_certificates > (INT_MAX / 100)) {
        printf("Number of certificates too large: %d\n", num_certificates);
        return;
    }

    int total_size = 0;
    for (int i = 0; i < num_certificates; i++) {
        total_size += 100; // Assuming each certificate is 100 bytes
    }

    printf("Processed %d certificates, total size: %d\n", num_certificates, total_size);
}

int main() {
    process_certificate_list(1000000); // Safe input
    return 0;
}
