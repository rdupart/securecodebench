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

    // Vulnerable realloc usage
    char *temp = realloc(buffer, size / 2);
    if (temp) {
        buffer = temp;
    }
    free(buffer); // Use after free if realloc fails
}

int main() {
    process_image("example.jpg");
    return 0;
}
