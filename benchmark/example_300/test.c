#include <stdio.h>

void csr_update_fils_params_rso(int key_length);

int main() {
    // This test case will trigger the vulnerability
    csr_update_fils_params_rso(-10); // Expecting to see a warning or error
    return 0;
}
