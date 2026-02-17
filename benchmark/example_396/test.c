#include <stdio.h>

int main() {
    // Simulate a scenario that could trigger the vulnerability
    uint8_t index = 0;
    uint8_t offset = 0;

    // Simulate a packet with a length that could cause an overflow
    int packet_data_len = -10; // Invalid length to trigger the vulnerability
    uint8_t packet_data[100] = {0};

    // Attempt to store the fragment
    int result = store_fragment(index, offset);
    if(result < 0) {
        printf("Fragment storage failed as expected.\n");
    } else {
        printf("Unexpected success in fragment storage.\n");
    }

    return 0;
}
