#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    void *userClient;
} SCSIClient;

void processClient(SCSIClient *client) {
    if (client->userClient == NULL) {
        // Vulnerability: Dereferencing a NULL pointer
        printf("Processing client ID: %d\n", client->id);
        // Potentially dangerous operation
        *((int *)client->userClient) = 42; // NULL pointer dereference
    }
}

int main() {
    SCSIClient *client = malloc(sizeof(SCSIClient));
    client->id = 1;
    client->userClient = NULL; // Simulating the vulnerability
    processClient(client);
    free(client);
    return 0;
}
