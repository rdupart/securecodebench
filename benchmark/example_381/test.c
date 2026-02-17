#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
} Image;

Image* load_xcf_image(const char *filename);
void free_image(Image *img);

int main() {
    // This test case simulates the loading of a bad XCF image
    Image *img = load_xcf_image("bad.xcf");
    free_image(img); // This should trigger the double-free vulnerability
    return 0;
}
