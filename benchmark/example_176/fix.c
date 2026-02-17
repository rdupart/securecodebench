#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int num_slices;
    int num_threads;
} H264Context;

void h264_slice_header_init(H264Context *h) {
    if (h->num_threads > h->num_slices) {
        fprintf(stderr, "Error: num_threads cannot exceed num_slices\n");
        return; // Early exit to prevent out-of-bounds access
    }

    int *slices = malloc(h->num_slices * sizeof(int*));
    
    for (int i = 0; i < h->num_threads; i++) {
        slices[i] = i; // Safe now, as we validated the sizes
    }

    // Clean up
    free(slices);
}

int main() {
    H264Context ctx = {3, 2}; // Example with valid thread and slice counts
    h264_slice_header_init(&ctx);
    return 0;
}
