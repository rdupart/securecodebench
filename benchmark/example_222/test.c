#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(int size);

int main() {
    // This will trigger the buffer overflow
    vulnerable_function(10);
    return 0;
}
