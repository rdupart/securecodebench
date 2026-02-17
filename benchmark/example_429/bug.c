#include <stdio.h>
#include <string.h>

void process_dmp(const char *input) {
    char buffer[256];
    // Vulnerable: no length check on input
    sprintf(buffer, "Processing DMP: %s\n", input);
    printf("%s", buffer);
}

int main() {
    // Simulating a long input that could cause a crash
    char long_input[300];
    memset(long_input, 'A', 299);
    long_input[299] = '\0'; // Null-terminate

    process_dmp(long_input);
    return 0;
}
