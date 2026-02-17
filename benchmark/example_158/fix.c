#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_string_read(const char *input) {
    char buffer[256];
    // Safe usage of user-controlled input
    snprintf(buffer, sizeof(buffer), "%s", input); // Use snprintf to avoid format string vulnerability
    printf("%s\n", buffer); // Print the buffer safely
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        safe_string_read(argv[1]);
    }
    return 0;
}
