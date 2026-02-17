#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void processU3DData(const char *data, size_t length);

int main() {
    // Test case: Triggering the vulnerability
    char data[1024];
    memset(data, 0, sizeof(data));
    unsigned int count = 15; // This should trigger the overflow
    memcpy(data, &count, sizeof(count));

    processU3DData(data, sizeof(data)); // This call should be monitored for overflow
    return 0;
}
