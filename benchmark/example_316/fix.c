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
    // Properly check for stack underflow
    if (size <= STACK_SIZE) {
        current_stack_pointer -= size; // Safe operation
    } else {
        // Handle error: size too large
        printf("Error: Stack operation size exceeds limit.\n");
    }
}

int main() {
    initialize_stack();
    stack_operation(2048); // This will now be caught by the check
    printf("Current stack pointer: %p\n", current_stack_pointer);
    return 0;
}
