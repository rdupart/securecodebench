#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input exceeds the buffer size and will trigger the overflow
    char input[300];
    memset(input, 'A', 299);
    input[299] = '\0'; // Null-terminate the string

    // Call the vulnerable function
    authenticate(input);
    return 0;
}
