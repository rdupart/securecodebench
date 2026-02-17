#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void LZWEncode(const unsigned char *input, size_t input_size) {
    unsigned char *output = malloc(input_size * 2); // Allocate output buffer
    if (!output) {
        perror("Failed to allocate memory");
        return;
    }

    size_t out_index = 0;
    for (size_t i = 0; i < input_size; i++) {
        // Simulate encoding process
        if (out_index >= input_size) {
            // Vulnerability: Buffer over-read if input is crafted
            unsigned char byte = input[i]; // Potential buffer over-read
            output[out_index++] = byte;
        }
    }

    free(output);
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
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *buffer = malloc(file_size);
    fread(buffer, 1, file_size, file);
    fclose(file);

    LZWEncode(buffer, file_size);
    free(buffer);
    return 0;
}
