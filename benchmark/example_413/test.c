#include <stdio.h>
#include <stdlib.h>

#define IS_UNDEF 0
#define Z_TYPE(x) ((x) ? IS_UNDEF : 1)

typedef struct {
    int top;
    int done;
} Stack;

typedef struct {
    void *data;
} Entry;

void vulnerable_function(Stack *stack, Entry *ent1) {
    if (Z_TYPE(ent1->data) == IS_UNDEF) {
        if (stack->top > 1) {
            stack->top--;
        } else {
            stack->done = 1;
        }
        efree(ent1);
        return;
    }
}

void efree(Entry *ent) {
    free(ent);
}

int main() {
    Stack stack = {1, 0}; // Set top to 1 to trigger the vulnerability
    Entry *ent1 = (Entry *)malloc(sizeof(Entry));
    ent1->data = NULL; // Simulating undefined data
    vulnerable_function(&stack, ent1); // This should cause a crash
    return 0;
}
