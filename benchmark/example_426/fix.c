#include <stdio.h>
#include <string.h>

void process_dhcp_packet(const char *packet) {
    char message[256];
    // Properly handle the packet to prevent format string vulnerability
    snprintf(message, sizeof(message), "%s", packet); // Fixed
    printf("DHCP Message: %s\n", message);
}

int main() {
    // Simulated crafted DHCP packet
    const char *crafted_packet = "Valid DHCP Message"; // Safe input
    process_dhcp_packet(crafted_packet);
    return 0;
}
