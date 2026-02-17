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
    
    // Check if data is NULL before accessing
    if (buf->data != NULL) {
        printf("After free: %s\n", buf->data); // Safe access
    } else {
        printf("Buffer data has been freed.\n");
    }

    free(buf); // Free the buffer structure
    return 0;
}
