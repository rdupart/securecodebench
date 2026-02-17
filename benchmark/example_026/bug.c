#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void touch_controller_function(char *input) {
    char buffer[BUFFER_SIZE];
    // Vulnerability: No bounds checking on input length
    strcpy(buffer, input); // Potential buffer overflow if input > BUFFER_SIZE
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        touch_controller_function(argv[1]);
    } else {
        printf("Usage: %s <input>\n", argv[0]);
    }
    return 0;
}
