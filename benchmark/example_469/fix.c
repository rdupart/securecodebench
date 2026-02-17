#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    unsigned int data_size;
    fread(&data_size, sizeof(data_size), 1, file);

    // Fix: Add a maximum size limit to prevent buffer overflow
    if (data_size > 1024 * 1024) { // Limit to 1MB
        fprintf(stderr, "Data size too large: %u\n", data_size);
        fclose(file);
        return;
    }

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
