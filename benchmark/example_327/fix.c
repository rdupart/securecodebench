#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->size > 0 && buf->data != NULL) {
        for (size_t i = 0; i < buf->size; i++) {
            printf("%d\n", buf->data[i]);
        }
    } else {
        printf("Buffer data is NULL or size is zero.\n");
    }
}

int main() {
    Buffer buf;
    buf.size = 5;
    buf.data = NULL; // Still simulating a NULL pointer

    processBuffer(&buf);
    return 0;
}
