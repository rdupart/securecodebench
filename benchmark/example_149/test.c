#include <stdio.h>
#include <limits.h>

void* opj_aligned_malloc(size_t size); // Declaration from vulnerable code

int main() {
    // Attempt to allocate a size that will cause an overflow
    size_t large_size = SIZE_MAX; // This will trigger the vulnerability
    void* ptr = opj_aligned_malloc(large_size);
    
    if (ptr == NULL) {
        printf("Memory allocation failed as expected\n");
    } else {
        printf("Memory allocation succeeded unexpectedly\n");
    }
    
    return 0;
}
