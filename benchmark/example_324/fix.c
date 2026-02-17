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
        printf("Buffer data is NULL or size is invalid.\n");
    }
}

int main() {
    Buffer *buf = malloc(sizeof(Buffer));
    buf->size = 5; // Simulating a valid size
    buf->data = NULL; // This will not cause a NULL pointer dereference now

    processBuffer(buf);

    free(buf);
    return 0;
}
