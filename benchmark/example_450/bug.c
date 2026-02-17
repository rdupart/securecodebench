#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void phar_fix_filepath(const char *path) {
    char buffer[256]; // Fixed-size buffer
    size_t len = strlen(path);

    // Vulnerability: No bounds checking on the length of 'path'
    if (len > 512) { // This check is insufficient
        printf("Path too long\n");
        return;
    }

    // Potential buffer overflow if 'path' is larger than 'buffer'
    strcpy(buffer, path);
    printf("Fixed path: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        phar_fix_filepath(argv[1]);
    }
    return 0;
}
