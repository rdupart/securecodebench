#include <stdio.h>
#include <string.h>

void authenticate(const char *username) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "User %s authenticated", username);
    printf(buffer); // Vulnerable line
}

int main() {
    // This test case triggers the vulnerability
    const char *malicious_username = "%25s%25p%25x%25n";
    authenticate(malicious_username); // This should crash the server
    return 0;
}
