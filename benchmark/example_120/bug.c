#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void use_after_free_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Hello, World!");

    // Free the buffer
    free(buf->data);

    // Use after free: accessing buf->data after it has been freed
    printf("%s\n", buf->data); // Vulnerability occurs here

    free(buf); // Free the struct itself
}

int main() {
    use_after_free_example();
    return 0;
}
