#include <stdio.h>
#include <stdlib.h>

int main() {
    // Test case that triggers the vulnerability with a zero byte
    char *input = "hello\0world"; // Input with a zero byte
    process_input(input); // This should lead to an out-of-bounds read
    return 0;
}
