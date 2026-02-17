#include <stdio.h>
#include <string.h>

int main() {
    // This input is designed to overflow the buffer in the vulnerable code
    char long_ip6addr[50] = "2001:0db8:85a3:0000:0000:8a2e:0370:7334"; // 39 characters
    sub_42261C(long_ip6addr); // Call the vulnerable function
    return 0;
}
