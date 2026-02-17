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
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(100);
    strcpy(buf->data, "Test data");

    // Trigger the use-after-free vulnerability
    free(buf->data);
    process(buf); // This should cause a problem

    free(buf);
}

int main() {
    test_vulnerability();
    return 0;
}
