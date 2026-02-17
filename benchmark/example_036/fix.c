#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BIND_NUM 256

void fromSetIpMacBind(char *bindnum) {
    char buffer[128];
    
    // Properly check the length of bindnum to prevent buffer overflow
    if (strlen(bindnum) >= sizeof(buffer)) {
        printf("Error: bindnum too long\n");
        return;
    }
    
    strcpy(buffer, bindnum);
    printf("Bind number set to: %s\n", buffer);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <bindnum>\n", argv[0]);
        return 1;
    }
    
    fromSetIpMacBind(argv[1]);
    return 0;
}
