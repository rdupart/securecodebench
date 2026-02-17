#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(const char *template) {
    char buffer[256];
    sprintf(buffer, template);
    printf("%s\n", buffer);
}

int main() {
    // This input could lead to a format string vulnerability
    vulnerable_function("%x %x %x %x");
    return 0;
}
