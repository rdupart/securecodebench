#include <stdio.h>
#include <string.h>

void conio_writestr(char *input) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), input);
    printf("%s\n", buffer);
}

int main() {
    // Test case that triggers the vulnerability
    char *attacker_input = "%x%x%x%x%x%x%x%x";
    conio_writestr(attacker_input); // This could cause a format string vulnerability
    return 0;
}
