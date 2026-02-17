#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void process(Buffer *buf) {
    printf("Processing: %s\n", buf->data);
}

void vulnerable_function() {
    Buffer *buf = malloc(sizeof(Buffer));
    buf->data = malloc(100);
    strcpy(buf->data, "Initial data");

    // Simulate freeing the buffer
    free(buf->data);
    // Use-after-free vulnerability
    process(buf); // buf->data is now dangling
    free(buf);
}

int main() {
    vulnerable_function();
    return 0;
}
