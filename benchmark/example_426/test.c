#include <stdio.h>
#include <string.h>

void process_dhcp_packet(const char *packet) {
    char message[256];
    snprintf(message, sizeof(message), packet);
    printf("DHCP Message: %s\n", message);
}

int main() {
    // Simulated crafted DHCP packet
    const char *crafted_packet = "%x%x%x%x"; // Format string exploit
    process_dhcp_packet(crafted_packet); // This should trigger the vulnerability
    return 0;
}
