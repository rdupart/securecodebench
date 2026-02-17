#include <stdio.h>
#include <stdlib.h>

void kbasep_vinstr_attach_client(int client_count) {
    // Vulnerable multiplication leading to integer overflow
    int size = client_count * sizeof(int);
    
    // Potential integer overflow if client_count is large
    int *clients = (int *)malloc(size);
    if (!clients) {
        perror("Failed to allocate memory");
        return;
    }

    // Simulate some operations
    for (int i = 0; i < client_count; i++) {
        clients[i] = i;
    }

    // Free the allocated memory
    free(clients);
}

int main() {
    kbasep_vinstr_attach_client(1000000000); // Example call with a large number
    return 0;
}
