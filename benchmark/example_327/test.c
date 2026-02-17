#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->size > 0) {
        // Vulnerable code that may cause a NULL pointer dereference
        for (size_t i = 0; i < buf->size; i++) {
            printf("%d\n", buf->data[i]);
        }
    }
}

int main() {
    Buffer buf;
    buf.size = 5;
    buf.data = NULL; // This will trigger the vulnerability

    processBuffer(&buf); // Expect a crash or undefined behavior
    return 0;
}
