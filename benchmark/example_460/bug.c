#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handlePPTPUserSetting(char *input) {
    char buffer[64]; // Vulnerable buffer
    int delno;

    // Simulating extraction of delno from input
    delno = atoi(input); // Vulnerable to buffer overflow

    // Vulnerable operation
    if (delno < 0 || delno > 100) {
        printf("Invalid delno value\n");
        return;
    }

    // Copying input without bounds checking
    strcpy(buffer, input); // Potential buffer overflow here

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
