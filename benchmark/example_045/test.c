#include <stdio.h>
#include <stdlib.h>

void vulnerable_concat(int *array1, size_t size1, int *array2, size_t size2);

int main() {
    int array1[] = {1, 2, 3};
    int array2[] = {4, 5, 6};
    
    // Triggering the vulnerability
    vulnerable_concat(array1, 3, array2, 3);
    
    return 0;
}
