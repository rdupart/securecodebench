#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    void *data;
} Device;

void handleRemoteDesktop(Device *device);

int main() {
    Device *device = malloc(sizeof(Device));
    device->id = 1;
    device->data = NULL; // Intentionally set to NULL to trigger vulnerability

    handleRemoteDesktop(device); // This should cause a crash in the vulnerable code

    free(device);
    return 0;
}
