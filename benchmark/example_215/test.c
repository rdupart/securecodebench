#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_function(char *input) {
    char buffer[256];
    strcpy(buffer, input);
    printf("Buffer content: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and will cause a buffer overflow
    char *long_input = "A long input string that exceeds the buffer size of 256 bytes. "
                       "A long input string that exceeds the buffer size of 256 bytes. "
                       "A long input string that exceeds the buffer size of 256 bytes. "
                       "A long input string that exceeds the buffer size of 256 bytes. "
                       "A long input string that exceeds the buffer size of 256 bytes. "
                       "A long input string that exceeds the buffer size of 256 bytes.";
    vulnerable_function(long_input);
    return 0;
}
