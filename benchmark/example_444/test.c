#include <stdio.h>
#include <string.h>

void authenticate(const char *screen_key, const char *display_name, const char *browser_name, const char *operation_system) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "Auth attempt: %s %s %s %s", screen_key, display_name, browser_name, operation_system);
    printf(buffer); // Vulnerable line
}

int main() {
    // Test case that triggers the vulnerability
    const char *malicious_input = "User input: %x %p %c %s";
    authenticate(malicious_input, "DisplayName", "BrowserName", "OSName");
    return 0;
}
