#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OVERFLOW_SIZE 300

int main() {
    char overflow_input[OVERFLOW_SIZE];
    memset(overflow_input, 'A', OVERFLOW_SIZE - 1);
    overflow_input[OVERFLOW_SIZE - 1] = '\0';

    // This should trigger the vulnerability
    char *args[] = {"vulnerable_program", overflow_input};
    process_request(args[1]);

    return 0;
}
