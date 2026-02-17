#include <stdio.h>
#include <stdint.h>

void MP4_EIA608_Convert(uint8_t *data, size_t size);

int main() {
    uint8_t data[4] = {0, 1, 2, 3};
    MP4_EIA608_Convert(data, 3); // This should trigger the vulnerability in the original code
    return 0;
}
