#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 256

void process_key_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char key[MAX_KEY_SIZE];
    // Vulnerable: no bounds checking on fgets
    while (fgets(key, sizeof(key), file)) {
        // Process the key (potentially unsafe operations)
        printf("Processing key: %s\n", key);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <key_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    process_key_file(argv[1]);
    return EXIT_SUCCESS;
}
