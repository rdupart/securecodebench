#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) return;

    size_t size = 1024;
    char *buffer = malloc(size);
    if (!buffer) {
        fclose(file);
        return;
    }

    // Simulate reading image data
    fread(buffer, 1, size, file);
    fclose(file);

    // Proper realloc usage
    char *temp = realloc(buffer, size / 2);
    if (temp) {
        buffer = temp;
    } else {
        // Handle realloc failure, do not free buffer here
        free(buffer);
        return;
    }

    // Use buffer safely here...

    free(buffer); // Safe to free
}

int main() {
    process_image("example.jpg");
    return 0;
}
