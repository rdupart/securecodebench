#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void virtual_file_ex(int num_files) {
    // Check for integer overflow
    if (num_files < 0 || num_files > INT_MAX / sizeof(char *)) {
        fprintf(stderr, "Invalid number of files\n");
        return;
    }

    char **file_names = malloc(num_files * sizeof(char *));
    if (file_names == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    for (int i = 0; i < num_files; i++) {
        file_names[i] = malloc(256);
        if (file_names[i] == NULL) {
            perror("Failed to allocate memory for file name");
            return;
        }
        snprintf(file_names[i], 256, "file%d.txt", i);
    }

    for (int i = 0; i < num_files; i++) {
        free(file_names[i]);
    }
    free(file_names);
}

int main(int argc, char *argv[]) {
    virtual_file_ex(100); // Safe usage
    return 0;
}
