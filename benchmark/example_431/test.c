#include <stdio.h>

void process_escape_codes(const char *input);

int main() {
    const char *test_input = "Hello\\eWorld"; // Example input
    process_escape_codes(test_input); // This should run without issue
    return 0;
}
