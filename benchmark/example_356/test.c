#include <stdio.h>
#include <string.h>

int main() {
    char long_input[100];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[99] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    idna_to_ascii_4i(long_input);
    return 0;
}
