#include <stdio.h>
#include <stdlib.h>

#define ZEND_MM_IS_SRUN 0x1
#define ZEND_MM_MAX_SMALL_SIZE 8192
#define ZEND_MM_SRUN_BIN_NUM(info) ((info) & 0xFF)

typedef struct {
    void *heap;
} zend_mm_chunk;

void *vulnerable_realloc(zend_mm_chunk *chunk, int info, size_t size);

int main() {
    zend_mm_chunk chunk;
    chunk.heap = malloc(1024); // Simulate allocated memory
    int info = ZEND_MM_IS_SRUN;
    
    // Trigger the vulnerability with a large size
    void *result = vulnerable_realloc(&chunk, info, 100000); // This could lead to an overflow
    if (result == NULL) {
        printf("Vulnerability triggered: NULL returned.\n");
    }
    free(chunk.heap);
    return 0;
}
