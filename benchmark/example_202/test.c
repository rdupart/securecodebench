#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a test file with a large size to trigger the vulnerability
    FILE *file = fopen("testfile.bin", "wb");
    if (!file) {
        perror("Failed to create test file");
        return 1;
    }

    unsigned int large_size = 2000000; // 2MB, exceeds the limit
    fwrite(&large_size, sizeof(large_size), 1, file);
    char *data = (char *)malloc(large_size);
    memset(data, 'A', large_size);
    fwrite(data, 1, large_size, file);
    free(data);
    fclose(file);

    // Run the vulnerable program
    system("./vulnerable_program testfile.bin");
    return 0;
}
