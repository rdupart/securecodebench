#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void CL_vsprintf(char *buffer, size_t buffer_size, const char *format, ...);

int main() {
    char buffer[50];
    const char *input = "This is a very long string that will overflow the buffer if not handled properly.";
    
    // This should trigger the vulnerability in the original code
    CL_vsprintf(buffer, sizeof(buffer), input);
    
    printf("%s\n", buffer);
    return 0;
}
