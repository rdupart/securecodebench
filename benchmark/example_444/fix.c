#include <stdio.h>
#include <string.h>

void authenticate(const char *screen_key, const char *display_name, const char *browser_name, const char *operation_system) {
    char buffer[256];
    
    // Properly formatted string to prevent format string vulnerability
    snprintf(buffer, sizeof(buffer), "Auth attempt: %s %s %s %s", screen_key, display_name, browser_name, operation_system);
    
    // Use a safe format string in printf
    printf("%s\n", buffer); // Fixed: use a format string to avoid vulnerability
}

int main() {
    const char *input = "User input: %x %p %c %s";
    authenticate(input, "DisplayName", "BrowserName", "OSName");
    return 0;
}
