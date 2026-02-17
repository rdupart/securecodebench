#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int width;
    int height;
} Video;

int ff_get_buffer(Video *video);

int main() {
    Video video = {1920, 1080};
    if (ff_get_buffer(&video) == -1) {
        printf("Buffer allocation failed, width and height may be preserved.\n");
    }
    // Here, we could trigger an out-of-bounds access if width/height are used without checking.
    return 0;
}
