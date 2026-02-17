#include <stdio.h>

void process_certificate_list(int num_certificates);

int main() {
    // This test case triggers the vulnerability
    process_certificate_list(-1); // Expected to print an error message
    return 0;
}
