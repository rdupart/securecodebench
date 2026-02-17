#include <stdio.h>
#include <string.h>

void authenticate(const char *username) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), "User %s logged in", username);
    printf(buffer); // Incorrect usage of printf
}

int main() {
    // Simulating an authentication attempt with a malicious username
    authenticate("%s%p%x%d");
    return 0;
}
