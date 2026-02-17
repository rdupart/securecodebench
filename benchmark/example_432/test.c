#include <stdio.h>

void vulnerable_function(const char *format, ...);

int main() {
    // This input can cause a buffer overflow if not handled correctly
    vulnerable_function("This is a very long string that exceeds the buffer size: %s", "This is a test string that is way too long for the buffer.");
    return 0;
}
