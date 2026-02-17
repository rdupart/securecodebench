#include <stdio.h>
#include <string.h>

int main() {
    // This input is longer than 64 characters and should trigger the vulnerability
    char long_input[100] = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    vulnerable_function(long_input);
    return 0;
}
