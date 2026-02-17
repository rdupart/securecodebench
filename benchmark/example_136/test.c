#include <stdio.h>
#include <stdlib.h>

int main() {
    // This test case simulates an overflow by passing a large size
    unsigned int large_size = 4294967295; // UINT_MAX
    process_dir_file(large_size); // This should trigger the overflow

    return 0;
}
