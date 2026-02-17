#include <stdio.h>

int fmt_okt_load_song(uint32_t plen);

int main() {
    uint32_t plen = 0x10000; // This should trigger the vulnerability
    int result = fmt_okt_load_song(plen);
    if (result == -1) {
        printf("Error: Invalid plen value.\n");
    } else {
        printf("Song loaded successfully.\n");
    }
    return 0;
}
