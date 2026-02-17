#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input will cause an overflow in the vulnerable code
    char *input = "100"; // Large input to trigger overflow
    getnum(input);
    return 0;
}
