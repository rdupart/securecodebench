#include <stdio.h>
#include <stdlib.h>
#include <png.h>

void png_rgb_to_gray(png_bytep rgb, png_bytep gray, int width, int height) {
    int i;
    for (i = 0; i < width * height; i++) {
        // Potential buffer overflow if rgb is not properly expanded
        gray[i] = (rgb[i * 3] * 299 + rgb[i * 3 + 1] * 587 + rgb[i * 3 + 2] * 114) / 1000;
    }
}

int main() {
    // Example usage of the vulnerable function
    int width = 10, height = 10;
    png_bytep rgb = (png_bytep)malloc(width * height * 3); // RGB data
    png_bytep gray = (png_bytep)malloc(width * height); // Grayscale data

    // Simulate reading a PNG image into rgb (omitted for brevity)
    
    png_rgb_to_gray(rgb, gray, width, height);

    free(rgb);
    free(gray);
    return 0;
}
