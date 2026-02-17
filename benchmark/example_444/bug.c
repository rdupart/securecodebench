#include <stdio.h>
#include <string.h>

void authenticate(const char *screen_key, const char *display_name, const char *browser_name, const char *operation_system) {
    char buffer[256];
    
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), "Auth attempt: %s %s %s %s", screen_key, display_name, browser_name, operation_system);
    
    // Simulate logging the authentication attempt
    printf(buffer); // This is where the vulnerability occurs
}

int main() {
    // Example input that could exploit the vulnerability
    const char *input = "User input: %x %p %c %s";
    authenticate(input, "DisplayName", "BrowserName", "OSName");
    return 0;
}
