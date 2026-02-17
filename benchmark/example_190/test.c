#include <stdio.h>
#include <string.h>

void appGet(char *hook) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), hook);
    printf(buffer); // Vulnerable line
}

int main() {
    // Triggering the vulnerability
    char *malicious_input = "%x %x %x %x"; // Example format string attack
    appGet(malicious_input);
    return 0;
}
