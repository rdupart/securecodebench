#include <stdio.h>
#include <string.h>

void process_device_name(const char *device_name) {
    char buffer[256];
    // Fixed: Use a safe format string
    snprintf(buffer, sizeof(buffer), "%s", device_name);
    printf("Device name: %s\n", buffer);
}

int main() {
    const char *malicious_device_name = "%x %x %x %x";
    process_device_name(malicious_device_name);
    return 0;
}
