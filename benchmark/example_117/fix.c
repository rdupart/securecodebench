#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void safe_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Sensitive data");

    // Properly handle the data before freeing
    printf("Data: %s\n", buf->data); // Safe access

    // Free the buffer
    free(buf->data);
    buf->data = NULL; // Avoid use-after-free

    // Free the struct itself
    free(buf);
}

int main() {
    safe_example();
    return 0;
}
