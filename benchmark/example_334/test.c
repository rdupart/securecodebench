#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(const char *input) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), input);
    printf(buffer); // Vulnerable line
}

int main() {
    // This input can trigger the vulnerability
    vulnerable_function("%x %x %x %x");
    return 0;
}
