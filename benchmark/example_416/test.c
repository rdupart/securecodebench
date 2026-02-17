#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int revoked;
} CRL;

typedef struct {
    CRL *crl;
} X509;

void verify_certificate(X509 *cert);

int main() {
    X509 *cert = malloc(sizeof(X509));
    cert->crl = NULL; // This will trigger the vulnerability
    verify_certificate(cert); // This should cause a crash in the vulnerable code
    free(cert);
    return 0;
}
