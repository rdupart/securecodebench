#include <stdio.h>
#include <stdlib.h>

void virtual_file_ex(int num_files);

int main() {
    // This test case triggers the integer overflow vulnerability
    virtual_file_ex(1000000000); // Large number leading to potential overflow
    return 0;
}
