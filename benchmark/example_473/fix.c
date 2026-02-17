#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_excel_data(const char *input) {
    char buffer[100];
    // Use strncpy to prevent buffer overflow
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null-termination
    printf("Processed data: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <excel_data>\n", argv[0]);
        return 1;
    }
    process_excel_data(argv[1]);
    return 0;
}
