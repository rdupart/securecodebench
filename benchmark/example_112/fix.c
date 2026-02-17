#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void safe_example() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Sensitive Data");

    // Properly nullifying the pointer after free
    free(buf->data);
    buf->data = NULL; // Prevent use-after-free

    // Safe check before accessing
    if (buf->data != NULL) {
        printf("Data: %s\n", buf->data);
    } else {
        printf("Data has been freed.\n");
    }

    // Freeing the structure itself
    free(buf);
}

int main() {
    safe_example();
    return 0;
}
