#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a test .dir file with a large size header
    FILE *file = fopen("test.dir", "wb");
    if (!file) {
        perror("Failed to create test file");
        return 1;
    }

    // Write a header with a large size (e.g., 2MB)
    unsigned int large_size = 2 * 1024 * 1024; // 2MB
    char header[8] = {0};
    memcpy(header + 4, &large_size, sizeof(large_size));
    fwrite(header, sizeof(char), 8, file);

    // Write dummy data
    char *data = (char *)malloc(large_size);
    fwrite(data, sizeof(char), large_size, file);
    free(data);

    fclose(file);
    return 0;
}
