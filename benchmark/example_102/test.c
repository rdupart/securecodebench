#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void processBuffer(Buffer *buf) {
    if (buf->data) {
        printf("Processing: %s\n", buf->data);
        free(buf->data); // Vulnerable line
    }
}

int main() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    processBuffer(buf);
    
    // Attempt to access freed memory
    printf("After free: %s\n", buf->data); // This triggers the vulnerability

    free(buf); // Free the buffer structure
    return 0;
}
