#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t length;
} Image;

void WriteEPTImage(const char *filename, Image *image);

int main() {
    Image *image = malloc(sizeof(Image));
    image->length = 10;
    image->data = malloc(image->length);
    memset(image->data, 0, image->length);
    
    // Trigger the vulnerability
    WriteEPTImage("output.ept", image);
    // Attempt to access image->data after it has been freed
    printf("Image data length: %zu\n", image->length); // Use after free

    free(image); // Clean up
    return 0;
}
