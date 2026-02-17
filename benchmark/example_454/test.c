#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parseSINGTable(const char *data, size_t length);

int main() {
    // Simulating a long input that could cause overflow
    char longInput[512];
    memset(longInput, 'A', sizeof(longInput) - 1);
    longInput[511] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    parseSINGTable(longInput, sizeof(longInput)); // Call with too much data
    return 0;
}
