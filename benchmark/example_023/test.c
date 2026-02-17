#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void LoadEncoding(const char *input) {
    char buffer[64];
    strcpy(buffer, input); // Vulnerable line
    printf("Loaded encoding: %s\n", buffer);
}

int main() {
    // Test case with a long input to trigger the vulnerability
    char *malicious_input = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    LoadEncoding(malicious_input);
    return 0;
}
