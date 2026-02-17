#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define OVERFLOW_INPUT "this_is_a_very_long_email_address_that_exceeds_the_buffer_size_limit"

int main() {
    // This input is designed to trigger the buffer overflow
    char *input = OVERFLOW_INPUT;
    printf("Triggering vulnerability...\n");
    SafeEmailFilter(input); // Call the vulnerable function
    return 0;
}
