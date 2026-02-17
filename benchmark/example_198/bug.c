#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void CL_vsprintf(char *buffer, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args); // Vulnerable to buffer overflow
    va_end(args);
}

int main() {
    char buffer[50];
    // Simulating a crafted string that exceeds buffer size
    const char *input = "This is a very long string that will overflow the buffer if not handled properly.";
    CL_vsprintf(buffer, input);
    printf("%s\n", buffer);
    return 0;
}
