#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int resource_id;
    void *resource_data;
} IOAccelSharedUserClient2;

void page_off_resource(IOAccelSharedUserClient2 *client);

int main() {
    IOAccelSharedUserClient2 *client = malloc(sizeof(IOAccelSharedUserClient2));
    client->resource_id = 1;
    client->resource_data = NULL; // This will trigger the vulnerability

    page_off_resource(client); // This should cause a NULL pointer dereference
    free(client);
    return 0;
}
