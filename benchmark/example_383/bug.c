#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void getnum(const char *input) {
    int num;
    // Vulnerable: no check for integer overflow
    num = atoi(input);
    
    // Simulating a stack-based buffer overflow
    char buffer[10];
    memset(buffer, 0, sizeof(buffer));
    
    // Potential overflow if num is too large
    for (int i = 0; i < num; i++) {
        buffer[i] = 'A'; // This can overflow buffer
    }
    
    printf("Buffer content: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <number>\n", argv[0]);
        return 1;
    }
    getnum(argv[1]);
    return 0;
}
