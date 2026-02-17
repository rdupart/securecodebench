#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Certificate;

void process_certificate(Certificate *cert) {
    if (cert == NULL) return;

    // Simulate processing the certificate
    printf("Processing certificate data: %s\n", cert->data);

    // Properly free the data only once
    char *temp = cert->data;
    cert->data = NULL; // Prevent double free
    free(temp);
}

int main() {
    Certificate *cert = malloc(sizeof(Certificate));
    cert->data = strdup("Sample Certificate Data");

    process_certificate(cert);
    free(cert); // Freeing the certificate structure
    return 0;
}
