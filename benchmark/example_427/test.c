#include <stdio.h>
#include <stdlib.h>

void process_template(const char *template) {
    printf(template); // Vulnerable code
}

int main() {
    // This input could trigger a format string vulnerability
    const char *malicious_input = "%x %x %x %x";
    process_template(malicious_input);
    return 0;
}
