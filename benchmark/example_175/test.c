#include <stdio.h>
#include <string.h>

void vulnerable_function(const char *input) {
    char buffer[100];
    snprintf(buffer, sizeof(buffer), input);
    printf(buffer);  // Vulnerable line
}

int main() {
    const char *user_input = "%x %x %x %x"; // Simulated user input
    vulnerable_function(user_input); // Triggering the vulnerability
    return 0;
}
