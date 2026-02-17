#include <stdio.h>
#include <fmt/core.h>

int main() {
    // Original test case
    fmt::format("{}", 42);

    // Fixed code that prevents memory corruption
    fmt::format("...........{:<77777.7p}", "foo");
    return 0;
}
