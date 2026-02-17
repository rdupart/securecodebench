#include <stdio.h>
#include <string.h>

void certificate_check(const char *serial_number, size_t length);

int main() {
    const char *serial = "1234567890";
    certificate_check(serial, strlen(serial)); // Normal case
    certificate_check(serial, 0); // This should be handled gracefully
    return 0;
}
