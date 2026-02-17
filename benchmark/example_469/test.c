#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a test file with a maliciously large size header
    FILE *file = fopen("malicious_file.bin", "wb");
    if (!file) {
        perror("Failed to create file");
        return 1;
    }

    unsigned int large_size = 2 * 1024 * 1024; // 2MB
    fwrite(&large_size, sizeof(large_size), 1, file);
    // Write some dummy data
    fwrite("A", 1, large_size, file);

    fclose(file);
    return 0;
}
