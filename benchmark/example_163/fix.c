#include <stdio.h>
#include <string.h>

void authenticate(const char *username) {
    char buffer[256];
    // Properly handle the format string
    snprintf(buffer, sizeof(buffer), "User %s authenticated", username);
    printf("%s\n", buffer); // Safe: fixed format string
}

int main() {
    // Simulate an authentication request with a safe username
    const char *safe_username = "user123";
    authenticate(safe_username);
    return 0;
}
