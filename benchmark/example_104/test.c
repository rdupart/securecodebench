#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Buffer;

void process(Buffer *buf) {
    printf("Processing: %s\n", buf->data);
}

void test_vulnerability() {
    Buffer *buf = malloc(sizeof(Buffer));
    buf->data = malloc(100);
    strcpy(buf->data, "Test data");

    // Trigger the vulnerability
    free(buf->data);
    process(buf); // This should cause undefined behavior
    free(buf);
}

int main() {
    test_vulnerability();
    return 0;
}
