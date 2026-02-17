#include <stdio.h>
#include <string.h>

void set_prompt(const char *input) {
    char prompt[256];
    snprintf(prompt, sizeof(prompt), input);
    printf(prompt);  // Vulnerable line
}

int main() {
    // Test input that could exploit the format string vulnerability
    const char *malicious_input = "%x %x %x %x";
    set_prompt(malicious_input);
    return 0;
}
