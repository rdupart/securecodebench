#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input is designed to overflow the buffer in the vulnerable function
    char *input = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    vulnerable_function(input);
    return 0;
}
