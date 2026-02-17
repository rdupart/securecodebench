#include <stdio.h>
#include <stdlib.h>

void copy_CTB_to_hv(int *src, int *dst, int size) {
    for (int i = 0; i < size; i++) {
        dst[i] = src[i];
    }
}

void hevc_write_frame(int width, int height, int *data) {
    if (width <= 0 || height <= 0) {
        return;
    }

    int size = width * height;

    // Prevent integer underflow
    if (size <= 0) {
        return;
    }

    int *buffer = (int *)malloc(size * sizeof(int));
    if (buffer == NULL) {
        return; // Handle memory allocation failure
    }

    copy_CTB_to_hv(data, buffer, size);
    // Process buffer...
    free(buffer);
}

int main() {
    int data[4] = {1, 2, 3, 4};
    hevc_write_frame(2, 2, data); // Valid call
    return 0;
}
