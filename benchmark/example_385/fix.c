#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void safe_function(int size) {
    // Check for potential overflow
    if (size > INT_MAX - 10) {
        fprintf(stderr, "Size is too large, potential overflow!\n");
        return;
    }

    int index = size + 10;
    int *array = (int *)malloc(index * sizeof(int));
    
    if (array == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    // Safe loop condition
    for (int i = 0; i < index; i++) {
        array[i] = i; // Safe access
    }

    free(array);
}

int main(int argc, char *argv[]) {
    int size = atoi(argv[1]);
    safe_function(size);
    return 0;
}
