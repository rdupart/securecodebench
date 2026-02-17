#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_excel_data(const char *input) {
    char buffer[100];
    // Vulnerable to buffer overflow if input is larger than buffer size
    strcpy(buffer, input);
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
