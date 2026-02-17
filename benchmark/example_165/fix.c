#include <stdio.h>
#include <string.h>

void conio_writestr(const char *input) {
    char buffer[256];
    // Fixed: Use a safe format string
    snprintf(buffer, sizeof(buffer), "%s", input);
    printf("%s\n", buffer);
}

int main() {
    // Simulating an attacker input
    char *attacker_input = "Safe input";
    conio_writestr(attacker_input);
    return 0;
}
