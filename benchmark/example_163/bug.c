#include <stdio.h>
#include <string.h>

void authenticate(const char *username) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), "User %s authenticated", username);
    printf(buffer); // Dangerous: user-controlled format string
}

int main() {
    // Simulate an authentication request with a malicious username
    const char *malicious_username = "%08x.AAAA.%08x.%08x";
    authenticate(malicious_username);
    return 0;
}
