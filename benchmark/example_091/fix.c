#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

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

    // Prevent integer overflow
    int large_value = 1000000;
    if (size > INT_MAX - large_value) {
        printf("Size too large, potential overflow\n");
        free(selection);
        return;
    }
    int total_size = size + large_value;

    // Allocate memory based on validated size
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
    process_selection(2147483647); // Large size to test fix
    return 0;
}
