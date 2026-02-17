#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->data) {
        printf("Processing: %s\n", buf->data);
        free(buf->data); // Use-after-free vulnerability here
    }
}

void example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    processBuffer(buf);
    
    // After freeing, buf->data is still accessed
    printf("Data after free: %s\n", buf->data); // Use-after-free access
    free(buf); // Freeing the buffer itself
}

int main() {
    example();
    return 0;
}
