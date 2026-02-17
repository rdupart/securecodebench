#include <stdio.h>
#include <string.h>

int main() {
    // This input exceeds the buffer size and will trigger the overflow
    char *input = "A very long string that exceeds the buffer size of 256 characters..."; // Add more characters to exceed 256
    for (int i = 0; i < 300; i++) {
        input[i] = 'A'; // Fill with 'A's
    }
    input[299] = '\0'; // Null-terminate
    vulnerable_function(input); // Call the vulnerable function
    return 0;
}
