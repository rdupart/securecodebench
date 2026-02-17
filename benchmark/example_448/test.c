#include <stdio.h>

void ff_dwt_decode(int levels, int *data, int data_size);

int main() {
    int data[] = {1, 2, 3, 4, 5};
    // This should trigger the vulnerability if levels is too high
    ff_dwt_decode(10, data, 5); // Potential out-of-bounds access
    return 0;
}
