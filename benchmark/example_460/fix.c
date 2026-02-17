#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handlePPTPUserSetting(char *input) {
    char buffer[64]; // Fixed buffer
    int delno;

    // Simulating extraction of delno from input
    delno = atoi(input); // Still needs validation

    // Vulnerable operation
    if (delno < 0 || delno > 100) {
        printf("Invalid delno value\n");
        return;
    }

    // Using strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Null-terminate

    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input>\n", argv[0]);
        return 1;
    }
    handlePPTPUserSetting(argv[1]);
    return 0;
}
