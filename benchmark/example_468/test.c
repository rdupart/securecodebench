#include <stdio.h>
#include <string.h>

void execute_command(const char *cmd) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), cmd);
    printf(buffer); // Vulnerable line
}

int main() {
    // Simulating an attack with format string
    char *malicious_input = "%x %x %x %x"; // Example of format string attack
    execute_command(malicious_input);
    return 0;
}
