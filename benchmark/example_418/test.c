#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int decrypt_use_count;
    void* decrypt_key;
    void* decrypt_update_key;
    int rc4_key_len;
    void* rc4_decrypt_key;
} rdpRdp;

BOOL security_decrypt(BYTE* data, int length, rdpRdp* rdp);

int main() {
    rdpRdp rdp = {0, NULL, NULL, 16, NULL}; // rc4_decrypt_key is NULL
    BYTE data[10];
    if (!security_decrypt(data, 10, &rdp)) {
        printf("Security check passed, no NULL dereference.\n");
    } else {
        printf("Vulnerability triggered!\n");
    }
    return 0;
}
