#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char *input = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    vulnerable_function(input);
    return 0;
}
