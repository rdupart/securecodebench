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

    // Vulnerability: double free if image->data is freed twice
    free(image->data);
    free(image->data); // This second free leads to use-after-free
}

int main() {
    Image *image = malloc(sizeof(Image));
    image->length = 10;
    image->data = malloc(image->length);
    memset(image->data, 0, image->length);
    
    WriteEPTImage("output.ept", image);
    return 0;
}
