#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    void *userClient;
} SCSIClient;

void processClient(SCSIClient *client) {
    if (client->userClient == NULL) {
        printf("Error: userClient is NULL for client ID: %d\n", client->id);
        return; // Properly handle the NULL pointer case
    }
    // Safe operation
    *((int *)client->userClient) = 42;
}

int main() {
    SCSIClient *client = malloc(sizeof(SCSIClient));
    client->id = 1;
    client->userClient = NULL; // Simulating the vulnerability
    processClient(client);
    free(client);
    return 0;
}
