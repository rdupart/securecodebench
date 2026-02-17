#include <stdio.h>
#include <stdlib.h>

int main() {
    // This test case will trigger the vulnerability if size is large enough
    int size = 1000000000; // Large value to cause overflow
    process_data(size);
    return 0;
}
