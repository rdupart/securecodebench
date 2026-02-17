#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    void *data;
} Device;

void handleRemoteDesktop(Device *device) {
    if (device == NULL) {
        return; // Check for null device pointer
    }

    // Simulate a remote desktop operation
    printf("Handling remote desktop for device ID: %d\n", device->id);

    // Dereference the data pointer without checking if it's NULL
    int value = *((int *)device->data); // Vulnerable line
    printf("Value: %d\n", value);
}

int main() {
    Device *device = malloc(sizeof(Device));
    device->id = 1;
    device->data = NULL; // This will cause a null pointer dereference

    handleRemoteDesktop(device);

    free(device);
    return 0;
}
