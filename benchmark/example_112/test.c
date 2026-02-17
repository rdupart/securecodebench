#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void trigger_vulnerability() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Sensitive Data");

    // Freeing the buffer
    free(buf->data);
    
    // Attempting to access freed memory
    printf("Data: %s\n", buf->data); // This line triggers the vulnerability

    // Freeing the structure itself
    free(buf);
}

int main() {
    trigger_vulnerability();
    return 0;
}
