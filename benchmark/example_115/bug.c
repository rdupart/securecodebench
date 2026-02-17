#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void use_after_free_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Sensitive data");

    // Free the memory
    free(buf->data);

    // Use-after-free vulnerability
    printf("Data: %s\n", buf->data); // Accessing freed memory

    free(buf); // Freeing the buffer structure
}

int main() {
    use_after_free_example();
    return 0;
}
