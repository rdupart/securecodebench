#include <stdio.h>
#include <string.h>

int main() {
    // This input is designed to trigger the vulnerability by exceeding the buffer size
    char *input = "A very long string that exceeds the expected buffer size and causes an integer overflow in the allocation logic.";
    read_string(input);
    return 0;
}
