#include <stdio.h>
#include <stdlib.h>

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
    
    if (ent1->data.type == 0) { // IS_UNDEF
        if (stack->top > 1) {
            stack->top--;
        } else {
            stack->done = 1;
        }
        free(ent1); // Vulnerable line
        return;
    }
}

int main() {
    stack_t stack = {1, 0}; // Stack with top <= 1
    entry *ent1 = NULL; // Simulate null pointer
    vulnerable_function(ent1, &stack); // Trigger vulnerability
    return 0;
}
