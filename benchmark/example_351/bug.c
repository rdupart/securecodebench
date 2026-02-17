#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void vulnerable_function(const char *input) {
    char buffer[64];
    // Vulnerable use of strncat without proper length checks
    strncat(buffer, input, sizeof(buffer)); // Potential buffer overflow
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        vulnerable_function(argv[1]);
    }
    return 0;
}
