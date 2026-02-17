#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char long_input[300]; // Input longer than the buffer
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[299] = '\0'; // Null-terminate

    // This should trigger the buffer overflow vulnerability
    formSetRebootTimer(long_input);
    return 0;
}
