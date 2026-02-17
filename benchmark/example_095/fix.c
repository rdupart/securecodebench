#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} CDwnBindInfo;

void safe_function() {
    CDwnBindInfo *info = (CDwnBindInfo *)malloc(sizeof(CDwnBindInfo));
    if (info == NULL) {
        return; // Handle allocation failure
    }
    
    info->data = 42;
    
    // Properly use the allocated memory before freeing it
    printf("Data: %d\n", info->data);
    
    free(info); // Free memory after use
}

int main() {
    safe_function();
    return 0;
}
