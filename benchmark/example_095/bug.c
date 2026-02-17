#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} CDwnBindInfo;

void vulnerable_function() {
    CDwnBindInfo *info = (CDwnBindInfo *)malloc(sizeof(CDwnBindInfo));
    if (info == NULL) {
        return; // Handle allocation failure
    }
    
    info->data = 42;
    free(info); // Use-after-free vulnerability occurs here

    // Simulating access after free
    printf("Data: %d\n", info->data); // Accessing freed memory
}

int main() {
    vulnerable_function();
    return 0;
}
