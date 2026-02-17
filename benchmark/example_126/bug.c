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

    // Double free vulnerability
    free(res->data); // First free
    free(res->data); // Second free - vulnerability
}

int main() {
    Resource res;
    process_resource(&res);
    return 0;
}
