#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_selection(int size) {
    if (size < 0) {
        printf("Invalid size\n");
        return;
    }

    // Simulating a selection attribute in a XUL tree element
    char *selection = malloc(size * sizeof(char));
    if (selection == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    // Simulate an integer overflow
    int large_value = 1000000;
    int total_size = size + large_value; // This could overflow

    // Allocate memory based on potentially overflowed value
    char *buffer = malloc(total_size * sizeof(char));
    if (buffer == NULL) {
        free(selection);
        printf("Memory allocation failed\n");
        return;
    }

    // Use the buffer (omitted for brevity)
    free(selection);
    free(buffer);
}

int main() {
    process_selection(2147483647); // Large size to trigger overflow
    return 0;
}
