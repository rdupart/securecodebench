#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void use_after_free_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "This is a test string.");

    // Free the buffer
    free(buf->data);

    // Use-after-free vulnerability: accessing freed memory
    printf("%s\n", buf->data); // Undefined behavior

    // Free the struct itself
    free(buf);
}

int main() {
    use_after_free_example();
    return 0;
}
