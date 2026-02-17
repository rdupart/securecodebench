#include <stdio.h>
#include <stdlib.h>

void vulnerable_function(int size);

int main() {
    // Test with a large size to trigger the vulnerability
    int large_size = INT_MAX; // This will cause an overflow
    vulnerable_function(large_size);
    return 0;
}
