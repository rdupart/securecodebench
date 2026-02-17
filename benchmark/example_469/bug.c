#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Assume we read a header that tells us how much data to expect
    unsigned int data_size;
    fread(&data_size, sizeof(data_size), 1, file);

    // Vulnerability: no bounds checking on data_size
    char *buffer = malloc(data_size);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        fclose(file);
        return;
    }

    fread(buffer, 1, data_size, file);
    // Process buffer...

    free(buffer);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    process_file(argv[1]);
    return 0;
}
