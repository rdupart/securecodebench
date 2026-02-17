#include <stdint.h>
#include <stdio.h>

#define STACK_SIZE 1024

uint8_t secure_stack[STACK_SIZE];
uint8_t *current_stack_pointer;

void initialize_stack() {
    current_stack_pointer = secure_stack + STACK_SIZE;
}

void stack_operation(uint32_t size) {
    if (size > STACK_SIZE) {
        current_stack_pointer -= size; // Vulnerable operation
    }
}

int main() {
    initialize_stack();
    stack_operation(2048); // Trigger the vulnerability
    printf("Current stack pointer: %p\n", current_stack_pointer);
    return 0;
}
