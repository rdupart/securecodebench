#include <stdio.h>
#include <stdlib.h>

void *emalloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        exit(EXIT_FAILURE);
    }
    return ptr;
}

size_t php_stream_read(void *stream, char *buf, size_t len) {
    return len; // Simulate reading from a stream
}

int main() {
    size_t len = (size_t)INT_MAX + 1; // Trigger the vulnerability
    vulnerable_function(len); // Call the vulnerable function
    return 0;
}
