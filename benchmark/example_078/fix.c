#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void safe_function(char *input) {
    char buffer[64];
    // Proper bounds checking to prevent buffer overflow
    if (strlen(input) >= sizeof(buffer)) {
        fprintf(stderr, "Input too long!\n");
        return;
    }
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    safe_function(argv[1]);
    return 0;
}
