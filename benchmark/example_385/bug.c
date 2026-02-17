#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(int size) {
    // Potentially unsafe integer operation
    int index = size + 10; // This can overflow if size is large
    int *array = (int *)malloc(index * sizeof(int));
    
    if (array == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    // Accessing out-of-bounds if overflow occurs
    for (int i = 0; i <= index; i++) {
        array[i] = i; // This can lead to a crash
    }

    free(array);
}

int main(int argc, char *argv[]) {
    int size = atoi(argv[1]);
    vulnerable_function(size);
    return 0;
}
