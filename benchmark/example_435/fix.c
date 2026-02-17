#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_unpack(const char *input) {
    char buffer[256];
    // Limit the format string to prevent format string vulnerabilities
    snprintf(buffer, sizeof(buffer), "%s", input); // Safe version
    printf("Unpacked data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_string>\n", argv[0]);
        return 1;
    }
    safe_unpack(argv[1]);
    return 0;
}
