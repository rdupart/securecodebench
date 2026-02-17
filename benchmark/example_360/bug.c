#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void ZIPEncode(const unsigned char *input, size_t input_size) {
    unsigned char buffer[256];
    size_t i;

    // Simulating a buffer over-read vulnerability
    for (i = 0; i <= input_size; i++) { // <= causes over-read
        buffer[i] = input[i]; // Potential buffer over-read here
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Failed to open file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *data = malloc(size);
    fread(data, 1, size, file);
    fclose(file);

    ZIPEncode(data, size);
    free(data);
    return 0;
}
