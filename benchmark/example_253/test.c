#include <stdio.h>
#include <stdlib.h>

ssize_t ReadProfileLong(int endian, const unsigned char *q) {
    return (ssize_t)(q[0] | (q[1] << 8) | (q[2] << 16) | (q[3] << 24));
}

void processProfile(const unsigned char *data, size_t length) {
    ssize_t offset;
    size_t number_bytes = 10; // Example size
    const unsigned char *q = data;

    while (q < data + length) {
        offset = (ssize_t) ReadProfileLong(0, q + 8);
        if (offset < 0 || (size_t)(offset + number_bytes) > length)
            continue;
        if (~length < number_bytes)
            continue;

        // Simulate a vulnerability by accessing invalid memory
        unsigned char *invalid_access = (unsigned char *)(data + offset);
        printf("%d\n", *invalid_access); // Potential use-after-free
        q += number_bytes; // Move to the next entry
    }
}

int main() {
    unsigned char data[100] = {0}; // Example data
    processProfile(data, sizeof(data));
    return 0;
}
