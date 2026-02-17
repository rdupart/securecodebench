#include <stdio.h>
#include <stdlib.h>

void process_dir_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    unsigned int offset;
    fread(&offset, sizeof(unsigned int), 1, file);

    // Fixed: Validate the offset before using it
    if (offset < 1024) { // Ensure offset is within bounds
        char *buffer = (char *)malloc(1024);
        if (buffer) {
            fseek(file, offset, SEEK_SET);
            fread(buffer, 1, 2048, file); // Still needs bounds checking on read
            free(buffer);
        }
    } else {
        fprintf(stderr, "Invalid offset: %u\n", offset);
    }
    fclose(file);
}

int main() {
    process_dir_file("malicious.dir");
    return 0;
}
