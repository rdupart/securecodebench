#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Create a long RPC request to trigger the vulnerability
    char long_request[300];
    memset(long_request, 'A', 299);
    long_request[299] = '\0'; // Null-terminate

    // Call the vulnerable function
    process_rpc_request(long_request);
    return 0;
}
