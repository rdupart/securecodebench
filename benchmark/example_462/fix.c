#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void SafeEmailFilter(char *input) {
    char buffer[BUFFER_SIZE];
    
    // Properly handle input to prevent buffer overflow
    strncpy(buffer, input, BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Ensure null termination
    
    printf("Filtered email: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <email>\n", argv[0]);
        return 1;
    }
    
    SafeEmailFilter(argv[1]);
    return 0;
}
