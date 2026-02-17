#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

struct adsp_rpc_msg {
    char buffer[BUFFER_SIZE];
};

void vulnerable_function(struct adsp_rpc_msg *msg, size_t size);

int main() {
    struct adsp_rpc_msg msg;
    size_t size = BUFFER_SIZE + 10; // Overflow size

    // Fill the buffer with data
    memset(msg.buffer, 'A', sizeof(msg.buffer));

    // Call the vulnerable function
    vulnerable_function(&msg, size);

    return 0;
}
