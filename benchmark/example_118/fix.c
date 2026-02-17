#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void safe_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "This is a test string.");

    // Use the data before freeing
    printf("%s\n", buf->data);

    // Free the buffer safely
    free(buf->data);
    buf->data = NULL; // Avoid dangling pointer

    // Free the struct itself
    free(buf);
}

int main() {
    safe_example();
    return 0;
}
