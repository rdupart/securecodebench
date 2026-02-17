#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->size > 0) {
        // Potential NULL pointer dereference if buf->data is NULL
        for (size_t i = 0; i < buf->size; i++) {
            printf("%d\n", buf->data[i]);
        }
    }
}

int main() {
    Buffer *buf = malloc(sizeof(Buffer));
    buf->size = 5; // Simulating a valid size
    buf->data = NULL; // This will cause a NULL pointer dereference

    processBuffer(buf);

    free(buf);
    return 0;
}
