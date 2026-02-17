#include <stdio.h>

void vulnerable_function(int size);

int main() {
    // Trigger the vulnerability
    vulnerable_function(-5); // This should demonstrate the integer underflow
    return 0;
}
