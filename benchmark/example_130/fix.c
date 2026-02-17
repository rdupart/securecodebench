#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t length;
} Image;

void WriteEPTImage(const char *filename, Image *image) {
    if (image == NULL || image->data == NULL) {
        return;
    }

    // Simulate writing image data to a file
    FILE *file = fopen(filename, "wb");
    if (file != NULL) {
        fwrite(image->data, 1, image->length, file);
        fclose(file);
    }

    // Properly free the image data only once
    unsigned char *temp = image->data;
    image->data = NULL; // Prevent double free
    free(temp);
}

int main() {
    Image *image = malloc(sizeof(Image));
    image->length = 10;
    image->data = malloc(image->length);
    memset(image->data, 0, image->length);
    
    WriteEPTImage("output.ept", image);
    free(image); // Free the image structure
    return 0;
}
