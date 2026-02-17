#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void SafeMacFilter(char *input) {
    char buffer[64]; // Vulnerable buffer
    strcpy(buffer, input); // Vulnerable function: stack-based buffer overflow
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <mac_address>\n", argv[0]);
        return 1;
    }
    SafeMacFilter(argv[1]);
    return 0;
}
