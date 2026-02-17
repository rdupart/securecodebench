#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SCAN_LIST_SIZE 256

void SetDlnaCfg(char *scanList) {
    char buffer[128]; // Vulnerable buffer
    sprintf(buffer, "Scan List: %s", scanList); // Potential buffer overflow
    printf("%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <scanList>\n", argv[0]);
        return 1;
    }
    SetDlnaCfg(argv[1]);
    return 0;
}
