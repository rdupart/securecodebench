#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int num_slices;
    int num_threads;
} H264Context;

void h264_slice_header_init(H264Context *h) {
    // Assume slices is an array of pointers to slice headers
    int *slices = malloc(h->num_slices * sizeof(int*));
    
    // Vulnerable code: no validation of num_threads against num_slices
    for (int i = 0; i < h->num_threads; i++) {
        slices[i] = i; // Potential out-of-bounds access if num_threads > num_slices
    }

    // Clean up
    free(slices);
}

int main() {
    H264Context ctx = {3, 5}; // Example with more threads than slices
    h264_slice_header_init(&ctx);
    return 0;
}
