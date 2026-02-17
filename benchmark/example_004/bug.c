#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATH 1024

void upload_shared_library(const char *path) {
    char buffer[MAX_PATH];
    // Vulnerable to remote code execution if 'path' is controlled by an attacker
    strcpy(buffer, path); // No bounds checking
    printf("Library uploaded: %s\n", buffer);
    // Assume the library is loaded and executed here
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <library_path>\n", argv[0]);
        return EXIT_FAILURE;
    }
    upload_shared_library(argv[1]);
    return EXIT_SUCCESS;
}
