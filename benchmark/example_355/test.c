#include <stdio.h>
#include <stdlib.h>

int main() {
    // This will trigger the vulnerability by passing a zero byte
    const char *input = "\0";
    process_input(input); // Call the vulnerable function directly
    return 0;
}
