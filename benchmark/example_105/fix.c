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

int main() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    processBuffer(buf);
    
    // Safe to access buf->data after it has been freed
    if (buf->data != NULL) {
        printf("Data after free: %s\n", buf->data); // No longer accessible
    } else {
        printf("Buffer data has been freed.\n");
    }

    free(buf); // Freeing the buffer structure
    return 0;
}
