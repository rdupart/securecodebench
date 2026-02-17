#include <stdint.h>
#include <stdio.h>

#define STACK_SIZE 1024

// Simulated stack for Secure World
uint8_t secure_stack[STACK_SIZE];

// Pointer to the current stack
uint8_t *current_stack_pointer;

// Function to initialize the stack pointer
void initialize_stack() {
    current_stack_pointer = secure_stack + STACK_SIZE; // Point to the top of the stack
}

// Function to simulate a stack operation
void stack_operation(uint32_t size) {
    // Vulnerable to stack underflow if size is not properly checked
    if (size > STACK_SIZE) {
        // Simulate stack underflow
        current_stack_pointer -= size; // Dangerous operation
    }
}

int main() {
    initialize_stack();
    stack_operation(2048); // This will cause a stack underflow
    printf("Current stack pointer: %p\n", current_stack_pointer);
    return 0;
}
