#include <stdio.h>
#include <stdlib.h>

int main() {
    // This input exceeds the buffer size and will trigger the vulnerability
    char *args[] = {
        "program_name",
        "192.168.1.1",
        "255.255.255.0",
        "192.168.1.254",
        "8.8.8.8",
        "8.8.4.4"
    };
    
    // Simulate calling the vulnerable function
    formSetRemoteInternetLanInfo(args[1], args[2], args[3], args[4], args[5]);
    return 0;
}
