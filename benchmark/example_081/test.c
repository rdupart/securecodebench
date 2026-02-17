#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_mpeg4_data(const char *data, size_t length);

int main() {
    // Test case to trigger the vulnerability
    char *crafted_data = (char *)malloc(300);
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    process_mpeg4_data(crafted_data, 300); 

    free(crafted_data);
    return 0;
}
