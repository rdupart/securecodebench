#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void execute_command(char *cmdinput) {
    char buffer[256];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, cmdinput, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null termination
    printf("Executing command: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return 1;
    }
    execute_command(argv[1]);
    return 0;
}
