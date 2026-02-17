#include <stdio.h>

void test_vulnerability() {
    // This will trigger the vulnerability due to uncontrolled format string
    char *malicious_fill = "%s"; // Malicious input
    vulnerable_function(malicious_fill, 10, 2, 0, 0);
}

int main() {
    test_vulnerability();
    return 0;
}
