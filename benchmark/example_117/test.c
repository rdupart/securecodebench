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

    // Free the buffer
    free(buf->data);
    
    // Attempt to access freed memory
    printf("Data: %s\n", buf->data); // This should trigger the vulnerability

    // Free the struct itself
    free(buf);
}

int main() {
    trigger_vulnerability();
    return 0;
}
