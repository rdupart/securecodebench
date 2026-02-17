#include <stdio.h>
#include <stdlib.h>

#define MAX_ARRAY_SIZE 10

void process_array(int count);

int main() {
    // Test case that triggers the vulnerability
    int count = 15; // This exceeds the MAX_ARRAY_SIZE
    process_array(count); // Should lead to out-of-bounds access in the vulnerable code
    return 0;
}
