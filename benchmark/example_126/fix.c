#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int *data;
} Resource;

void process_resource(Resource *res) {
    res->data = (int *)malloc(sizeof(int) * 10);
    if (res->data == NULL) {
        return;
    }

    // Simulate some processing
    for (int i = 0; i < 10; i++) {
        res->data[i] = i;
    }

    // Properly free and set to NULL to avoid double free
    free(res->data); // First free
    res->data = NULL; // Avoid double free
}

int main() {
    Resource res;
    process_resource(&res);
    return 0;
}
