#include <stdio.h>
#include <string.h>

void process_device_name(const char *device_name) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), device_name);
    printf("Device name: %s\n", buffer);
}

int main() {
    // This test case triggers the vulnerability
    const char *malicious_device_name = "%x %x %x %x";
    process_device_name(malicious_device_name); // This should crash or behave unexpectedly
    return 0;
}
