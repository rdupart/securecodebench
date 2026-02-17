#include <stdio.h>
#include <stdint.h>

void asf_write_packet(uint32_t pts);

int main() {
    // This test case simulates an overflow scenario
    printf("Testing with crafted PTS value...\n");
    asf_write_packet(UINT32_MAX); // This should trigger the overflow check
    return 0;
}
