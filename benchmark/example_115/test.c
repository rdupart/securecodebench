#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void trigger_vulnerability() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Sensitive data");

    // Free the memory
    free(buf->data);

    // Attempt to access freed memory
    printf("Data: %s\n", buf->data); // This may cause undefined behavior

    free(buf); // Freeing the buffer structure
}

int main() {
    trigger_vulnerability();
    return 0;
}
