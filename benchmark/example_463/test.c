#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void SafeMacFilter(char *input);

int main() {
    // This input exceeds the buffer size and triggers the overflow
    char malicious_input[100] = "01:23:45:67:89:AB:CD:EF:GH:IJ:KL:MN:OP:QR:ST:UV";
    SafeMacFilter(malicious_input);
    return 0;
}
