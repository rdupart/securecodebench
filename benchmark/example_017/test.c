#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input is designed to trigger the vulnerability
    char *input = "A long string that exceeds the buffer size and will cause a buffer overflow if not handled properly.";
    vulnerable_function(input);
    return 0;
}
