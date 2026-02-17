#include <stdio.h>
#include <limits.h>

struct buffer_params {
    unsigned int fragment_size;
    unsigned int fragments;
};

struct stream_ops {
    void (*copy)(void);
};

struct stream {
    struct stream_ops *ops;
};

int snd_compr_allocate_buffer(struct buffer_params *params, struct stream *stream);

int main() {
    struct buffer_params params = {UINT_MAX, 2}; // This will cause an overflow
    struct stream stream = {NULL};
    int result = snd_compr_allocate_buffer(&params, &stream);
    if (result == -22) {
        printf("Error: Invalid parameters detected.\n");
    } else {
        printf("Buffer allocated successfully.\n");
    }
    return 0;
}
