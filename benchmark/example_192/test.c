#include <stdio.h>
#include <stdlib.h>

void log_message(const char *message) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), message);
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    // Test case that triggers the vulnerability
    char *malicious_input = "%x %x %x %x"; // Example of format string attack
    log_message(malicious_input);
    return EXIT_SUCCESS;
}
