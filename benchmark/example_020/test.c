#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void png_rgb_to_gray(png_bytep rgb, png_bytep gray, int width, int height);

int main() {
    int width = 10, height = 10;
    png_bytep rgb = (png_bytep)malloc(width * height * 2); // Incorrect size to trigger overflow
    png_bytep gray = (png_bytep)malloc(width * height);

    // Fill rgb with dummy data
    memset(rgb, 255, width * height * 2); // Overfill the buffer

    // Call the vulnerable function
    png_rgb_to_gray(rgb, gray, width, height); // This should trigger a buffer overflow

    free(rgb);
    free(gray);
    return 0;
}
