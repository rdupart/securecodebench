#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void trigger_vulnerability() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    // Free the buffer
    free(buf->data);

    // Attempt to access freed memory
    printf("%s\n", buf->data); // This line triggers the vulnerability

    // Free the struct itself
    free(buf);
}

int main() {
    trigger_vulnerability();
    return 0;
}
