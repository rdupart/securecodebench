#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int resource_id;
    void *resource_data;
} IOAccelSharedUserClient2;

void page_off_resource(IOAccelSharedUserClient2 *client) {
    // Vulnerable to NULL pointer dereference
    if (client->resource_data == NULL) {
        // Dereferencing NULL pointer
        printf("Resource ID: %d\n", client->resource_id);
        return;
    }
    
    // Process resource data
    printf("Processing resource data...\n");
}

int main() {
    IOAccelSharedUserClient2 *client = malloc(sizeof(IOAccelSharedUserClient2));
    client->resource_id = 1;
    client->resource_data = NULL; // Simulating the vulnerability

    page_off_resource(client);
    free(client);
    return 0;
}
