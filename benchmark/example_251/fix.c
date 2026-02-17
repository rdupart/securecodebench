#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    unsigned char *buf_;
} jas_stream_t;

int mem_close(jas_stream_t *m, int bufsize) {
    unsigned char *buf;

    // assert(m->buf_);
    assert(bufsize >= 0);
    if (!(buf = realloc(m->buf_, bufsize * sizeof(unsigned char))) && bufsize) {
        return -1;
    }
    m->buf_ = buf;
    return 0;
}

int main() {
    jas_stream_t stream;
    stream.buf_ = malloc(10);
    mem_close(&stream, 20);
    free(stream.buf_);
    return 0;
}
