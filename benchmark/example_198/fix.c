#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void CL_vsprintf(char *buffer, size_t buffer_size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    // Use vsnprintf to prevent buffer overflow
    vsnprintf(buffer, buffer_size, format, args);
    va_end(args);
}

int main() {
    char buffer[50];
    const char *input = "This is a very long string that will overflow the buffer if not handled properly.";
    CL_vsprintf(buffer, sizeof(buffer), input);
    printf("%s\n", buffer);
    return 0;
}
