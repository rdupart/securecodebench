#include <stdio.h>
#include <stdlib.h>

#define ZEND_MM_IS_SRUN 0x1
#define ZEND_MM_MAX_SMALL_SIZE 8192
#define ZEND_MM_SRUN_BIN_NUM(info) ((info) & 0xFF)
#define ZEND_MM_SMALL_SIZE_TO_BIN(size) ((size) / 8)
#define ZEND_MM_CHECK(condition, message) if (!(condition)) { fprintf(stderr, "%s\n", message); exit(1); }

typedef struct {
    void *heap;
} zend_mm_chunk;

void *fixed_realloc(zend_mm_chunk *chunk, int info, size_t size) {
    ZEND_MM_CHECK(chunk->heap != NULL, "zend_mm_heap corrupted");
    if (info & ZEND_MM_IS_SRUN) {
        int old_bin_num = ZEND_MM_SRUN_BIN_NUM(info);
        size_t old_size = old_bin_num * 8; // Simulated old size
        if (size <= ZEND_MM_MAX_SMALL_SIZE) {
            int bin_num = ZEND_MM_SMALL_SIZE_TO_BIN(size);
            if (old_bin_num == bin_num) {
                return chunk; // Safe return
            }
        }
    }
    return NULL;
}
