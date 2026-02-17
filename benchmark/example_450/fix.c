#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void phar_fix_filepath(const char *path) {
    char buffer[256]; // Fixed-size buffer
    size_t len = strlen(path);

    // Proper bounds checking to prevent buffer overflow
    if (len >= sizeof(buffer)) {
        printf("Path too long\n");
        return;
    }

    // Safe copy using strncpy to prevent overflow
    strncpy(buffer, path, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate the buffer
    printf("Fixed path: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        phar_fix_filepath(argv[1]);
    }
    return 0;
}
