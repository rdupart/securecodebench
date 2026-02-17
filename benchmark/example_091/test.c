#include <stdio.h>
#include <stdlib.h>

void process_selection(int size);

int main() {
    // This test case triggers the vulnerability by passing a large size
    process_selection(2147483647); // Large size to trigger overflow
    return 0;
}
