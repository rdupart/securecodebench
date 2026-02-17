#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    // This input is designed to overflow the buffer in the vulnerable code
    char *rtf_data = malloc(300);
    memset(rtf_data, 'A', 299);
    rtf_data[299] = '\0'; // Null-terminate the string

    // Call the vulnerable function
    process_rtf_data(rtf_data);
    
    free(rtf_data);
    return 0;
}
