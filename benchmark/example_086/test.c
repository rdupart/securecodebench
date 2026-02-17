#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char long_input[100];
    memset(long_input, 'A', 99);
    long_input[99] = '\0'; // Null-terminate

    // This should trigger the buffer overflow in the vulnerable code
    char *argv[] = {"vulnerable_program", long_input};
    vulnerable_function(argv[1]);
    return 0;
}
