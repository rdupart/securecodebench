#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a file with a large content to trigger the vulnerability
    FILE *file = fopen("testfile.txt", "wb");
    if (!file) {
        perror("Failed to create test file");
        return EXIT_FAILURE;
    }

    // Write more than 256 bytes to the file
    char large_data[512];
    memset(large_data, 'A', sizeof(large_data));
    fwrite(large_data, 1, sizeof(large_data), file);
    fclose(file);

    // Now run the vulnerable program on the created file
    system("./vulnerable_program testfile.txt");

    return EXIT_SUCCESS;
}
