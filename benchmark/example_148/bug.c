#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void opj_tcd_init_tile(int32_t num_tiles, int32_t tile_width, int32_t tile_height) {
    // Potential integer overflow when calculating total size
    int32_t total_size = num_tiles * tile_width * tile_height;
    
    // Allocate memory for tiles
    int32_t *tiles = (int32_t *)malloc(total_size * sizeof(int32_t));
    if (!tiles) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    // Initialize tiles
    for (int32_t i = 0; i < total_size; i++) {
        tiles[i] = 0;
    }
    
    free(tiles);
}

int main() {
    // Example call with values that could cause overflow
    opj_tcd_init_tile(INT32_MAX, 2, 2);
    return 0;
}
