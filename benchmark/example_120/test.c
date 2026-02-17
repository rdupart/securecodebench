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

    // Attempt to use the freed memory
    printf("%s\n", buf->data); // This line triggers the vulnerability

    free(buf); // Free the struct itself
}

int main() {
    trigger_vulnerability();
    return 0;
}
