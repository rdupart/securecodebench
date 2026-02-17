#include <stdio.h>
#include <stdint.h>
#include <limits.h>

void asf_write_packet(uint32_t pts) {
    uint32_t packet_size = 100; // Fixed packet size
    uint32_t total_size = 0;

    // Check for potential overflow before adding
    if (pts > UINT32_MAX - total_size) {
        fprintf(stderr, "Error: Integer overflow detected!\n");
        return;
    }
    
    total_size += pts; // Safe addition now

    // Write packet to output (simulated)
    printf("Writing packet with total size: %u\n", total_size);
}

int main() {
    // Simulate a crafted PTS value that could cause overflow
    asf_write_packet(UINT32_MAX); // This will now be handled safely
    return 0;
}
