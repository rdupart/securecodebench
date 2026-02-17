#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    unsigned char *buf_;
} jas_stream_t;

int mem_close(jas_stream_t *m, int bufsize);

int main() {
    jas_stream_t stream;
    stream.buf_ = malloc(10);
    free(stream.buf_); // Simulate double free vulnerability
    stream.buf_ = NULL; // Reset to avoid using freed memory
    int result = mem_close(&stream, 0); // Trigger the vulnerability
    printf("Result: %d\n", result);
    return 0;
}
