#include <stdio.h>
#include <stdlib.h>

#define MAX_MODE 10

typedef struct {
    int mode;
    int buffer[MAX_MODE];
} ImageBuffer;

void process_image(ImageBuffer *img_buf) {
    if (img_buf->mode < 0 || img_buf->mode >= MAX_MODE) {
        printf("Invalid mode: %d\n", img_buf->mode);
        return; // Prevent out-of-bounds access
    }
    printf("Processing image with mode: %d\n", img_buf->mode);
    img_buf->buffer[img_buf->mode] = 1; // Safe access
}

int main() {
    ImageBuffer *img_buf = malloc(sizeof(ImageBuffer));
    img_buf->mode = 15; // Invalid mode
    process_image(img_buf); // This should trigger the invalid mode message
    free(img_buf);
    return 0;
}
