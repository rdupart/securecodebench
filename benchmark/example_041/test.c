#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // This input is designed to trigger the buffer overflow
    char *input = "This is a very long input string that exceeds the buffer size!";
    char *argv[] = { "test_program", input };
    formSetVlanPolicy(argv[1]); // This should cause an overflow in the vulnerable code
    return 0;
}
