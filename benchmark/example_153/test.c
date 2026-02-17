#include <stdio.h>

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
    if (size <= 0) {
        return;
    }

    int *buffer = (int *)malloc(size * sizeof(int));
    if (buffer == NULL) {
        return;
    }

    copy_CTB_to_hv(data, buffer, size);
    free(buffer);
}

int main() {
    int data[4] = {1, 2, 3, 4};
    hevc_write_frame(-1, 2, data); // This should trigger the vulnerability
    return 0;
}
