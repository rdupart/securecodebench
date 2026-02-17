#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    void* context;
    void* server;
    struct {
        size_t cbBuffer;
        void* pvBuffer;
    } negoToken, pubKeyAuth, authInfo;
} CredSSP;

void fixed_function(CredSSP* credssp) {
    ZeroMemory(&credssp->negoToken, sizeof(credssp->negoToken));
    ZeroMemory(&credssp->pubKeyAuth, sizeof(credssp->pubKeyAuth));
    ZeroMemory(&credssp->authInfo, sizeof(credssp->authInfo));
    SecInvalidateHandle(&credssp->context);

    if (credssp->server) {
        printf("Server is connected.\n");
    }
}

void ZeroMemory(void* dest, size_t size) {
    memset(dest, 0, size);
}

void SecInvalidateHandle(void** handle) {
    *handle = NULL; // Invalidate the handle
}

int main() {
    CredSSP* credssp = (CredSSP*)malloc(sizeof(CredSSP));
    if (credssp) {
        fixed_function(credssp);
        free(credssp);
    }
    return 0;
}
