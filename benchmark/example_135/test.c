#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main() {
    // This test case simulates a large input that could cause an overflow
    int large_input = INT_MAX; // This could lead to an overflow in the original code
    process_dir_file(large_input);
    return 0;
}
