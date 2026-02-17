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

    // Use the data before freeing
    printf("Data: %s\n", buf->data);

    // Free the memory safely
    free(buf->data);
    buf->data = NULL; // Avoid dangling pointer

    free(buf); // Freeing the buffer structure
}

int main() {
    safe_example();
    return 0;
}
