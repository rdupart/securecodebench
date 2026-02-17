#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // This test case simulates a crafted iWork file content that exceeds buffer size
    char *crafted_input = malloc(300);
    memset(crafted_input, 'A', 299);
    crafted_input[299] = '\0'; // Null-terminate

    // Call the vulnerable function
    process_iwork_file(crafted_input);

    free(crafted_input);
    return 0;
}
