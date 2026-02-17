#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->size > 0) {
        // Vulnerable code: dereferencing NULL pointer
        for (size_t i = 0; i < buf->size; i++) {
            printf("%d\n", buf->data[i]);
        }
    }
}

int main() {
    Buffer *buf = malloc(sizeof(Buffer));
    buf->size = 5; // Simulating a valid size
    buf->data = NULL; // This will trigger the vulnerability

    processBuffer(buf); // This will cause a crash

    free(buf);
    return 0;
}
