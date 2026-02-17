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

    // Safely free the buffer and set pointer to NULL
    free(buf->data);
    buf->data = NULL; // Prevent use after free

    // Check if data is NULL before accessing
    if (buf->data != NULL) {
        printf("%s\n", buf->data);
    } else {
        printf("Buffer has been freed.\n");
    }

    free(buf); // Free the struct itself
}

int main() {
    safe_example();
    return 0;
}
