#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_excel_data(const char *input) {
    char buffer[100];
    strcpy(buffer, input); // Vulnerable code
    printf("Processed data: %s\n", buffer);
}

int main() {
    // Test case to trigger buffer overflow
    char long_input[150];
    memset(long_input, 'A', sizeof(long_input) - 1);
    long_input[149] = '\0'; // Null-terminate
    process_excel_data(long_input); // This should cause a buffer overflow
    return 0;
}
