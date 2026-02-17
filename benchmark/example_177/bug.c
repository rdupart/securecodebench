#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
} Video;

int ff_get_buffer(Video *video) {
    int size = video->width * video->height * 3; // Assuming RGB
    unsigned char *buffer = malloc(size);
    if (!buffer) {
        // Error handling but width and height are preserved
        return -1;
    }
    // Simulate processing the buffer
    // ...
    free(buffer);
    return 0;
}

int main() {
    Video video = {1920, 1080};
    ff_get_buffer(&video);
    return 0;
}
