#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void vulnerable_concat(int *array1, size_t size1, int *array2, size_t size2) {
    int *result = malloc((size1 + size2) * sizeof(int));
    if (!result) {
        return; // Handle memory allocation failure
    }
    
    // Copy first array
    for (size_t i = 0; i < size1; i++) {
        result[i] = array1[i];
    }
    
    // Copy second array
    for (size_t j = 0; j <= size2; j++) { // Off-by-one error here
        result[size1 + j] = array2[j]; // Potential out-of-bounds read
    }
    
    // Print result (for demonstration purposes)
    for (size_t k = 0; k < size1 + size2; k++) {
        printf("%d ", result[k]);
    }
    printf("\n");
    
    free(result);
}

int main() {
    int array1[] = {1, 2, 3};
    int array2[] = {4, 5, 6};
    vulnerable_concat(array1, 3, array2, 3);
    return 0;
}
