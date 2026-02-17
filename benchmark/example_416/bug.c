#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int revoked;
} CRL;

typedef struct {
    CRL *crl;
} X509;

void verify_certificate(X509 *cert) {
    if (cert->crl == NULL) {
        // Vulnerability: Dereferencing a NULL pointer
        printf("CRL revoked status: %d\n", cert->crl->revoked);
    } else {
        printf("CRL is available.\n");
    }
}

int main() {
    X509 *cert = malloc(sizeof(X509));
    cert->crl = NULL; // Simulating a NULL pointer dereference
    verify_certificate(cert);
    free(cert);
    return 0;
}
