#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create a test key file with a long key to trigger the vulnerability
    FILE *file = fopen("test_key.txt", "w");
    if (!file) {
        perror("Failed to create test file");
        return EXIT_FAILURE;
    }
    // Write a long key that exceeds the buffer size
    fprintf(file, "This is a very long key that exceeds the buffer size limit of the application, which should trigger a buffer overflow.\n");
    fclose(file);

    // Run the vulnerable program
    system("./vulnerable_program test_key.txt");
    return EXIT_SUCCESS;
}
