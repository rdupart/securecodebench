#include <stdio.h>
#include <stdlib.h>

void process_certificate_list(int num_certificates) {
    // Vulnerable code: potential integer underflow
    if (num_certificates < 0) {
        printf("Invalid number of certificates: %d\n", num_certificates);
        return;
    }

    // Simulating processing of certificates
    int total_size = 0;
    for (int i = 0; i < num_certificates; i++) {
        total_size += 100; // Assuming each certificate is 100 bytes
    }

    // Simulating a crash if total_size is negative due to underflow
    if (total_size < 0) {
        printf("Total size overflowed: %d\n", total_size);
        exit(EXIT_FAILURE);
    }

    printf("Processed %d certificates, total size: %d\n", num_certificates, total_size);
}

int main() {
    process_certificate_list(-5); // This should trigger the vulnerability
    return 0;
}
