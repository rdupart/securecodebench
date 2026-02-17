#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void safe_function(const char *input) {
    char buffer[64] = {0}; // Initialize buffer to avoid garbage values
    // Use strncat with proper size checks
    strncat(buffer, input, sizeof(buffer) - strlen(buffer) - 1); // Prevent overflow
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        safe_function(argv[1]);
    }
    return 0;
}
