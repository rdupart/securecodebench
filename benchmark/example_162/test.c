#include <stdio.h>
#include <string.h>

void authenticate(const char *username) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "User %s logged in", username);
    printf(buffer); // Vulnerable to format string attack
}

int main() {
    // This test case will trigger the vulnerability
    authenticate("%08x.AAAA.%08x.%08x");
    return 0;
}
