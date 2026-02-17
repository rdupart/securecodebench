#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

void getnum(const char *input) {
    long num;
    // Fixed: check for integer overflow
    num = strtol(input, NULL, 10);
    
    if (num < 0 || num > 9) {
        fprintf(stderr, "Invalid number: %ld\n", num);
        return;
    }
    
    char buffer[10];
    memset(buffer, 0, sizeof(buffer));
    
    // Safe loop, num is now validated
    for (long i = 0; i < num; i++) {
        buffer[i] = 'A'; // Safe as num is validated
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
