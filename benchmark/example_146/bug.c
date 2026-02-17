#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int thick;
    int alphaBlendingFlag;
    int sx, sy;
} gdImage;

void* gdCalloc(size_t num, size_t size) {
    return calloc(num, size);
}

int overflow2(size_t size, int value) {
    return (size_t)value > (size_t)(-1) / size;
}

void gdImageAALine(gdImage* im, int x1, int y1, int x2, int y2, int color) {
    // Implementation omitted for brevity
}

void vulnerable_function(int sx, int sy) {
    gdImage* im = (gdImage*)gdCalloc(1, sizeof(gdImage));
    if (im == NULL) return;

    if (overflow2(sizeof(unsigned char *), sx)) {
        return;
    }

    int thick = im->thick; // Potential integer overflow

    // Further processing...
}
