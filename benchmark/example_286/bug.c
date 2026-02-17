#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void virtual_file_ex(int num_files) {
    // Simulating a buffer for file names
    char **file_names = malloc(num_files * sizeof(char *));
    if (file_names == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    for (int i = 0; i < num_files; i++) {
        // Simulating a potential integer overflow
        file_names[i] = malloc(256);
        if (file_names[i] == NULL) {
            perror("Failed to allocate memory for file name");
            return;
        }
        // Simulate reading a file name
        snprintf(file_names[i], 256, "file%d.txt", i);
    }

    // Free allocated memory
    for (int i = 0; i < num_files; i++) {
        free(file_names[i]);
    }
    free(file_names);
}

int main(int argc, char *argv[]) {
    // Example usage
    virtual_file_ex(1000000000); // This can cause an integer overflow
    return 0;
}
