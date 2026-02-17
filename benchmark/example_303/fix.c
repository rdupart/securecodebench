#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void process_recording_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Fixed: Check for potential overflow
    if (filesize < 0 || filesize > INT_MAX) {
        fprintf(stderr, "Invalid file size: %ld\n", filesize);
        fclose(file);
        return;
    }

    int buffer_size = (int)(filesize + 1);
    char *buffer = (char *)malloc(buffer_size);
    if (!buffer) {
        perror("Failed to allocate memory");
        fclose(file);
        return;
    }

    fread(buffer, 1, filesize, file);
    // Process the buffer...
    printf("Processing %s of size %ld bytes\n", filename, filesize);

    free(buffer);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    process_recording_file(argv[1]);
    return 0;
}
