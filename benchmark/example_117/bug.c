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

    // Free the buffer
    free(buf->data);
    
    // Use-after-free vulnerability: accessing freed memory
    printf("Data: %s\n", buf->data); // This is unsafe

    // Free the struct itself
    free(buf);
}

int main() {
    use_after_free_example();
    return 0;
}
