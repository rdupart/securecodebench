#include <stdio.h>
#include <string.h>

void process_device_name(const char *device_name) {
    char buffer[256];
    // Vulnerable to format string attack
    snprintf(buffer, sizeof(buffer), device_name);
    printf("Device name: %s\n", buffer);
}

int main() {
    // Simulating a device name that could be provided by a remote attacker
    const char *malicious_device_name = "%x %x %x %x";
    process_device_name(malicious_device_name);
    return 0;
}
