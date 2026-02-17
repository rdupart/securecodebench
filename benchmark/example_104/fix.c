#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void process(Buffer *buf) {
    printf("Processing: %s\n", buf->data);
}

void fixed_function() {
    Buffer *buf = malloc(sizeof(Buffer));
    buf->data = malloc(100);
    strcpy(buf->data, "Initial data");

    // Process before freeing the buffer
    process(buf);

    // Free the buffer safely
    free(buf->data);
    free(buf);
}

int main() {
    fixed_function();
    return 0;
}
