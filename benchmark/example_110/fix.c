#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->data) {
        printf("Processing: %s\n", buf->data);
        free(buf->data);
        buf->data = NULL; // Prevent use-after-free
    }
}

void example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    processBuffer(buf);
    
    // Safely check if data is NULL after free
    if (buf->data != NULL) {
        printf("Data after free: %s\n", buf->data); // Safe access
    } else {
        printf("Data has been freed.\n");
    }
    
    free(buf); // Freeing the buffer itself
}

int main() {
    example();
    return 0;
}
