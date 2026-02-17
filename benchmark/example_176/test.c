#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int num_slices;
    int num_threads;
} H264Context;

void h264_slice_header_init(H264Context *h);

int main() {
    H264Context ctx = {3, 5}; // This should trigger the vulnerability
    h264_slice_header_init(&ctx);
    return 0;
}
