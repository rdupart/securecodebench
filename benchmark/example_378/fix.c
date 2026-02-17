#include <stdlib.h>
#include <gd.h>

void gdImagePngPtr(gdImagePtr im, FILE *out) {
    if (im->colorsTotal == 0) {
        // Only free the palette if it is not already freed
        if (im->palette) {
            free(im->palette);
            im->palette = NULL; // Prevent double free
        }
    }
    
    // Other processing...
    if (im->palette) {
        // Ensure we do not free it again if it was already freed
        free(im->palette);
        im->palette = NULL; // Prevent double free
    }
}
