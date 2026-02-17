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

void vulnerable_function(CredSSP* credssp) {
    ZeroMemory(&credssp->negoToken, sizeof(credssp->negoToken));
    ZeroMemory(&credssp->pubKeyAuth, sizeof(credssp->pubKeyAuth));
    ZeroMemory(&credssp->authInfo, sizeof(credssp->authInfo));

    if (credssp->server) {
        // Potentially dereference a NULL pointer if server is not initialized
        printf("Server is connected.\n");
    }
}

void ZeroMemory(void* dest, size_t size) {
    memset(dest, 0, size);
}

int main() {
    CredSSP* credssp = (CredSSP*)malloc(sizeof(CredSSP));
    if (credssp) {
        vulnerable_function(credssp);
        free(credssp);
    }
    return 0;
}
