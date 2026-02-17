#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void test_vulnerability() {
    WebSocketChannel channel;
    init_channel(&channel);
    
    // Attempt to trigger the overflow
    receive_data(&channel, SIZE_MAX); // This can trigger overflow
    free(channel.buffer);
}

int main() {
    test_vulnerability();
    return 0;
}
