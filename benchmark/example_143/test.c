#include <stdio.h>
#include <stdlib.h>

void kbasep_vinstr_attach_client(int client_count);

int main() {
    // This test case will trigger the vulnerability
    kbasep_vinstr_attach_client(1000000000); // Large value to cause overflow
    return 0;
}
