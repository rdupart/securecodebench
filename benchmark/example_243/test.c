#include <stdio.h>
#include <string.h>

int main() {
    // This test case will trigger the vulnerability if run with the vulnerable code
    char long_input[300];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[299] = '\0'; // Null-terminate

    // Simulate calling the vulnerable function
    process_pdf(long_input, strlen(long_input)); // This should cause a buffer overflow
    return 0;
}
