#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input will cause an integer overflow in the vulnerable code
    char *args[] = {"program_name", "4294967295"}; // Max uint32_t
    int argc = 2;

    // Simulate calling the main function
    return main(argc, args);
}
