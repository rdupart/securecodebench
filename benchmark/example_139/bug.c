#include <stdio.h>
#include <stdint.h>

void asf_write_packet(uint32_t pts) {
    // Simulating an integer overflow vulnerability
    uint32_t packet_size = 100; // Fixed packet size
    uint32_t total_size = 0;

    // Potentially unsafe addition
    total_size += pts; // pts can be crafted to cause overflow

    // Write packet to output (simulated)
    printf("Writing packet with total size: %u\n", total_size);
}

int main() {
    // Simulate a crafted PTS value that could cause overflow
    asf_write_packet(UINT32_MAX); // This could cause an overflow
    return 0;
}
