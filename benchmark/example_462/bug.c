#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 64

void SafeEmailFilter(char *input) {
    char buffer[BUFFER_SIZE];
    
    // Vulnerable to buffer overflow
    strcpy(buffer, input);
    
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
