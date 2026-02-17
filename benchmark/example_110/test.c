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
    }
}

void trigger_vulnerability() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    processBuffer(buf);
    
    // Attempt to access freed memory
    printf("Data after free: %s\n", buf->data); // This line triggers the vulnerability
    free(buf);
}

int main() {
    trigger_vulnerability();
    return 0;
}
