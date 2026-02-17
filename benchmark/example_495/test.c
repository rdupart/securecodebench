#include <stdio.h>
#include <string.h>

void vulnerable_function(char *input);

int main() {
    char long_input[300];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[299] = '\0'; // Null terminate

    vulnerable_function(long_input); // This should trigger the overflow
    return 0;
}
