#include <stdio.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[100];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), input);
    printf(buffer);  // Improper use of printf with user-controlled input
}

int main() {
    const char *user_input = "%x %x %x %x"; // Simulated user input
    vulnerable_function(user_input);
    return 0;
}
