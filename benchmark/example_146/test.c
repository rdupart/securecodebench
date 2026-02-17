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

void vulnerable_function(int sx) {
    gdImage* im = (gdImage*)gdCalloc(1, sizeof(gdImage));
    if (im == NULL) return;

    if (overflow2(sizeof(unsigned char *), sx)) {
        printf("Overflow detected!\n");
        return;
    }

    // Simulate further processing that could lead to a crash
}

int main() {
    vulnerable_function(INT_MAX); // Trigger the vulnerability
    return 0;
}
