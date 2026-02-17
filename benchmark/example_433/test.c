#include <stdio.h>
#include <fmt/core.h>

int main() {
    // Test case that triggers the vulnerability
    // This will cause a SIGSEGV if the format specifier is invalid
    fmt::format("{:<77777.7p}", "foo");
    return 0;
}
