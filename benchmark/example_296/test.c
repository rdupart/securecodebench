#include <stdio.h>
#include <stdlib.h>

int main() {
    // This test case triggers the integer overflow vulnerability
    // by passing a large size value.
    char *args[] = {"program_name", "2147483647"};
    int argc = 2;

    // Simulate passing large size
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <size>\n", args[0]);
        return EXIT_FAILURE;
    }

    int size = atoi(args[1]);
    process_data(size); // Call the vulnerable function
    return EXIT_SUCCESS;
}
