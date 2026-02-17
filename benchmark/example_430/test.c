#include <stdio.h>
#include <stdlib.h>

int main() {
    // This test case will trigger the vulnerability
    char *long_input = "A very long string that exceeds the buffer size.........................................................................................";
    yajl_string_decode(long_input);
    return 0;
}
