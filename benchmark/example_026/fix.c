#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void touch_controller_function(char *input) {
    char buffer[BUFFER_SIZE];
    // Proper bounds checking to prevent buffer overflow
    if (strlen(input) >= BUFFER_SIZE) {
        fprintf(stderr, "Input too long!\n");
        return;
    }
    strcpy(buffer, input);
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
