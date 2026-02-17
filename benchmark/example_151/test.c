#include <stdio.h>

void renderTable(int rows, int cols);

int main() {
    // This test case aims to trigger the integer overflow vulnerability
    renderTable(1000000, 1000000); // Should be tested against the fixed version
    return 0;
}
