#include <stdio.h>
#include <fmt/core.h>

int main() {
    // Vulnerable code that can cause a SIGSEGV
    fmt::format("{}", 42);
    return 0;
}
