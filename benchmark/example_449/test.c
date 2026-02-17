#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char long_command[300];
    memset(long_command, 'A', 299);
    long_command[299] = '\0'; // Null-terminate the string

    // This should trigger the buffer overflow in the vulnerable code
    char *argv[] = {"vulnerable_program", long_command};
    execute_command(argv[1]);

    return 0;
}
