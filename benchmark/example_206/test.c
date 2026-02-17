#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LONG_INPUT "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"

int main() {
    char *argv[] = { "test_program", LONG_INPUT };
    vulnerable_function(argv[1]); // This should trigger a buffer overflow
    return 0;
}
