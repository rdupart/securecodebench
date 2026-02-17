#include <stdio.h>
#include <string.h>

int main() {
    // This input is designed to overflow the buffer in the vulnerable code
    char input[300];
    memset(input, 'A', sizeof(input) - 1);
    input[sizeof(input) - 1] = '\0'; // Null-terminate
    printf("Triggering vulnerability with input: %s\n", input);
    process_data(input); // Call the vulnerable function
    return 0;
}
