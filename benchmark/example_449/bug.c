#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    strcpy(buffer, command); // Vulnerable to buffer overflow
    printf("Executing command: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return 1;
    }
    execute_command(argv[1]);
    return 0;
}
