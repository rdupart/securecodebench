#include <stdio.h>
#include <limits.h>

void process_data(int size);

int main() {
    // Test case that triggers the vulnerability
    process_data(INT_MAX);
    return 0;
}
