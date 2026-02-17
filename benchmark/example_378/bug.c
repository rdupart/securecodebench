#include <stdlib.h>
#include <gd.h>

void gdImagePngPtr(gdImagePtr im, FILE *out) {
    if (im->colorsTotal == 0) {
        // Double free vulnerability: freeing the palette when it has no colors
        free(im->palette);
        im->palette = NULL; // This line can lead to double free if called again
    }
    
    // Other processing...
    if (im->palette) {
        // Simulate a second free on the same pointer
        free(im->palette);
    }
}
