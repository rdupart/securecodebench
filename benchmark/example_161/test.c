#include <stdio.h>
#include <string.h>

void execute_command(const char *command) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), command);
    printf(buffer); // Vulnerable line
}

int main() {
    // This input could exploit the format string vulnerability
    char *malicious_input = "%x %x %x %x";
    execute_command(malicious_input);
    return 0;
}
