#include <stdio.h>
#include <limits.h>

void opj_tcd_init_tile(int32_t num_tiles, int32_t tile_width, int32_t tile_height);

int main() {
    // Triggering the vulnerability with maximum integer values
    opj_tcd_init_tile(INT32_MAX, 2, 2); // This should trigger overflow
    return 0;
}
