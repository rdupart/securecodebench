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
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Initial data");

    // Simulate use-after-free vulnerability
    free(buf->data);
    process(buf); // Use-after-free occurs here

    free(buf);
}

int main() {
    vulnerable_function();
    return 0;
}
