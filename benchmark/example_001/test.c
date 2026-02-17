#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // This input is 100 characters long and ends with a backslash, triggering the vulnerability.
    char input[101] = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\\";
    if (argc > 1) {
        printf("Input provided: %s\n", argv[1]);
    } else {
        printf("Triggering vulnerability with input: %s\n", input);
        vulnerable_function(input);
    }
    return 0;
}
