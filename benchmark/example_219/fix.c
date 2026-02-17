#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void fixed_function(char *input) {
    char buffer[256];
    // Properly check the length of input to prevent buffer overflow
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
    fixed_function(argv[1]);
    return 0;
}
