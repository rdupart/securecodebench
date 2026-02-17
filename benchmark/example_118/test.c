#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void trigger_vulnerability() {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "This is a test string.");

    // Free the buffer
    free(buf->data);

    // Trigger the vulnerability
    printf("%s\n", buf->data); // This line may cause a crash or unexpected behavior

    free(buf);
}

int main() {
    trigger_vulnerability();
    return 0;
}
