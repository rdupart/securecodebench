#include <stdio.h>
#include <string.h>

void vulnerable_printf(const char *format, const char *input);

int main() {
    // Create a long input that could trigger the vulnerability
    char long_input[1000];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[999] = '\0';

    // Call the vulnerable function
    vulnerable_printf("%s\n", long_input);
    return 0;
}
