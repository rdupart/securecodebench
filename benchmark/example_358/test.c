#include <stdio.h>
#include <string.h>

void stringprep_utf8_nfkc_normalize(const char *input);

int main() {
    const char *malicious_input = "\xC0"; // Invalid UTF-8 sequence
    stringprep_utf8_nfkc_normalize(malicious_input); // Trigger vulnerability
    return 0;
}
