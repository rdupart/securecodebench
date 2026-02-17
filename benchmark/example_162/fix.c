#include <stdio.h>
#include <string.h>

void authenticate(const char *username) {
    char buffer[256];
    // Properly format the string to prevent format string vulnerability
    snprintf(buffer, sizeof(buffer), "User %s logged in", username);
    printf("%s\n", buffer); // Correct usage of printf
}

int main() {
    // Simulating an authentication attempt with a safe username
    authenticate("user123");
    return 0;
}
