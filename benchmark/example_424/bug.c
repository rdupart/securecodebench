#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int type;
    void *value;
} JSValue;

void js_break_continue(JSValue *context) {
    if (context == NULL) {
        // Dereferencing a NULL pointer here leads to a crash.
        printf("Continuing execution with value: %d\n", *(int *)context->value);
    }
}

int main() {
    JSValue *context = NULL; // Simulating a malformed input
    js_break_continue(context); // This will cause a NULL pointer dereference
    return 0;
}
