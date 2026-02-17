#include <stdio.h>
#include <string.h>

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char large_input[300];
    memset(large_input, 'A', sizeof(large_input) - 1);
    large_input[sizeof(large_input) - 1] = '\0';

    // Call the vulnerable function
    parsePowerPoint95(large_input);
    return 0;
}
