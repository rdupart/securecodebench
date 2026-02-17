#include <stdio.h>
#include <stdlib.h>

#define IS_UNDEF 0

typedef struct {
    int type;
} zval;

typedef struct {
    zval data;
} entry;

typedef struct {
    int top;
    int done;
} stack_t;

void vulnerable_function(entry *ent1, stack_t *stack) {
    if (ent1 == NULL) {
        return; // Prevent dereferencing null pointer
    }
    
    if (ent1->data.type == IS_UNDEF) {
        if (stack->top > 1) {
            stack->top--;
        } else {
            stack->done = 1;
        }
        free(ent1); // Potential null dereference if ent1 is NULL
        return;
    }
}
