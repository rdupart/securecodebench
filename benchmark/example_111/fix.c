#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void process(Buffer *buf) {
    if (buf->data) {
        printf("Processing: %s\n", buf->data);
    } else {
        printf("Buffer data is not available.\n");
    }
}

void fixed_function() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Initial data");

    // Properly manage memory
    process(buf);

    free(buf->data);
    free(buf);
}

int main() {
    fixed_function();
    return 0;
}
