#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void process_asset_entries(char *data, size_t length);

int main() {
    // Simulating a crafted Shockwave file input
    char *crafted_data = (char *)malloc(300); // 300 bytes, larger than buffer
    memset(crafted_data, 'A', 299);
    crafted_data[299] = '\0'; // Null-terminate

    // This should trigger the vulnerability in the original code
    process_asset_entries(crafted_data, 300); 

    free(crafted_data);
    return 0;
}
