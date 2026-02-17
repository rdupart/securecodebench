#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void safe_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    // Safely use the buffer
    printf("%s\n", buf->data);

    // Free the buffer and set pointer to NULL to prevent use-after-free
    free(buf->data);
    buf->data = NULL;

    // Free the struct itself
    free(buf);
}

int main() {
    safe_example();
    return 0;
}
