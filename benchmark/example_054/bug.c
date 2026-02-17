#include <stdio.h>
#include <stdlib.h>

void process_dir_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Read a value from the file that will be used in calculations
    unsigned int offset;
    fread(&offset, sizeof(unsigned int), 1, file);

    // Vulnerable: using the offset without validation
    char *buffer = (char *)malloc(1024);
    if (buffer) {
        // Potential buffer overflow if offset is too large
        fseek(file, offset, SEEK_SET);
        fread(buffer, 1, 2048, file); // Unsafe read
        free(buffer);
    }
    fclose(file);
}

int main() {
    process_dir_file("malicious.dir");
    return 0;
}
