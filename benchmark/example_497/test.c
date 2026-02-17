#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define INPUT_SIZE 128

int main() {
    char input[INPUT_SIZE];
    memset(input, 'A', INPUT_SIZE - 1);
    input[INPUT_SIZE - 1] = '\0'; // Null terminate

    // Simulate calling the vulnerable function
    int result = vulnerable_function(input);
    printf("Result: %d\n", result);
    return 0;
}
