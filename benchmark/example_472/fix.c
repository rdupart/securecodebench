#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_function(char *input) {
    char buffer[10];
    // Use snprintf to prevent buffer overflow
    snprintf(buffer, sizeof(buffer), "%s", input);
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        safe_function(argv[1]);
    } else {
        printf("Usage: %s <input>\n", argv[0]);
    }
    return 0;
}
