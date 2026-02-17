#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void unsafe_string_read(char *input) {
    char buffer[256];
    // Vulnerable to format string attack
    sprintf(buffer, input); // Unsafe usage of user-controlled input
    printf(buffer); // Potentially executing arbitrary code
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        unsafe_string_read(argv[1]);
    }
    return 0;
}
