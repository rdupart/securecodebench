#include <stdio.h>
#include <stdarg.h>

void udisks_log(const char *format, ...) {
    va_list args;
    va_start(args, format);
    // Fixed: Use a safe format string
    vprintf("Filesystem label: %s\n", args);
    va_end(args);
}

int main() {
    // Simulating a safe filesystem label
    udisks_log("%s", "my_filesystem_label");
    return 0;
}
