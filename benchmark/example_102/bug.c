#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->data) {
        printf("Processing: %s\n", buf->data);
        free(buf->data); // Use-after-free vulnerability
    }
}

int main() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    processBuffer(buf);
    
    // buf->data is now freed, but we still access it
    printf("After free: %s\n", buf->data); // Use-after-free occurs here

    free(buf); // Free the buffer structure
    return 0;
}
