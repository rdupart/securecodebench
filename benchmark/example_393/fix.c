#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t length;
    char *data;
} Reply;

void process_reply_record_v3(Reply reply) {
    // Fixed: Check for the length of reply.data
    if (reply.length > sizeof(char) * 255) {
        fprintf(stderr, "Error: reply.data length exceeds buffer size\n");
        return;
    }
    
    char buffer[256];
    memcpy(buffer, reply.data, reply.length);
    buffer[reply.length] = '\0'; // Ensure null-termination
    printf("Processed reply: %s\n", buffer);
}

int main() {
    Reply reply;
    reply.length = 10; // Safe length
    reply.data = malloc(reply.length);
    memset(reply.data, 'A', reply.length - 1);
    reply.data[reply.length - 1] = '\0'; // Null-terminate

    process_reply_record_v3(reply);
    free(reply.data);
    return 0;
}
