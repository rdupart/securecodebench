#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
} CDwnBindInfo;

void test_vulnerability() {
    CDwnBindInfo *info = (CDwnBindInfo *)malloc(sizeof(CDwnBindInfo));
    if (info == NULL) {
        return; // Handle allocation failure
    }
    
    info->data = 42;
    free(info); // Freeing memory

    // Attempt to access freed memory
    printf("Attempting to access freed memory: %d\n", info->data); // Vulnerable access
}

int main() {
    test_vulnerability();
    return 0;
}
