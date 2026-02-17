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
    // Fixed: using fgets with a size limit
    while (fgets(key, sizeof(key), file)) {
        // Ensure null-termination and check for overflow
        if (strlen(key) >= sizeof(key) - 1) {
            fprintf(stderr, "Key too long, potential overflow avoided.\n");
            break;
        }
        // Process the key (safe operations)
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
