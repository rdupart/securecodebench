#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_dir_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Read header
    char header[8];
    fread(header, sizeof(char), 8, file);

    // Assume the header contains the size of the data
    unsigned int data_size;
    memcpy(&data_size, header + 4, sizeof(data_size));

    // Check for size limits to prevent buffer overflow
    if (data_size > 1024 * 1024) { // Limit to 1MB for example
        fprintf(stderr, "Data size too large: %u\n", data_size);
        fclose(file);
        return;
    }

    char *buffer = (char *)malloc(data_size);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return;
    }

    fread(buffer, sizeof(char), data_size, file);
    printf("Processing %s with size %u\n", filename, data_size);

    free(buffer);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <dir_file>\n", argv[0]);
        return 1;
    }
    process_dir_file(argv[1]);
    return 0;
}
