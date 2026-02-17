#include <stdio.h>
#include <string.h>

void conio_writestr(char *input) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), input);
    printf("%s\n", buffer);
}

int main() {
    // Simulating an attacker input
    char *attacker_input = "%x%x%x%x%x%x%x%x";
    conio_writestr(attacker_input);
    return 0;
}
