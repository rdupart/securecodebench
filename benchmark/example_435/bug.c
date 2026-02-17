#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_unpack(const char *input) {
    char buffer[256];
    // Simulating the unpacking process
    // An attacker could control the format string here
    sprintf(buffer, input); // Vulnerable to format string attack
    printf("Unpacked data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <format_string>\n", argv[0]);
        return 1;
    }
    vulnerable_unpack(argv[1]);
    return 0;
}
