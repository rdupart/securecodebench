#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int offset;
} t_chunk_info;

int gd2_compressed(int fmt) {
    return fmt == 1; // Simulated condition for compression
}

int gdGetInt(int *value, FILE *in) {
    return fscanf(in, "%d", value); // Simulated input read
}

void gdFree(void *ptr) {
    free(ptr);
}

void *gdCalloc(size_t count, size_t size) {
    return calloc(count, size);
}

void vulnerable_function(int *fmt, int *ncx, int *ncy, FILE *in) {
    int nc, sidx, i;
    t_chunk_info *cidx;

    if (gd2_compressed(*fmt)) {
        nc = (*ncx) * (*ncy);
        sidx = sizeof(t_chunk_info) * nc;
        if (sidx <= 0) {
            goto fail1;
        }
        cidx = gdCalloc(sidx, 1);
        for (i = 0; i < nc; i++) {
            if (gdGetInt(&cidx[i].offset, in) != 1) {
                gdFree(cidx);
                return;
            }
        }
        gdFree(cidx);
    }
fail1:
    printf("Failed to allocate chunk index entries.\n");
}
