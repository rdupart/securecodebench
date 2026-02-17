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
    Buffer buf;
    buf.size = 5;
    buf.data = NULL; // Simulating a NULL pointer dereference scenario

    processBuffer(&buf);
    return 0;
}
