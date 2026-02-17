#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BIND_NUM 256

void fromSetIpMacBind(char *bindnum) {
    char buffer[128];
    strcpy(buffer, bindnum);
    printf("Bind number set to: %s\n", buffer);
}

int main() {
    // This input exceeds the buffer size and triggers the vulnerability
    char *long_input = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";
    fromSetIpMacBind(long_input);
    return 0;
}
