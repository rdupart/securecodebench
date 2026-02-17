#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t length;
    char *data;
} Reply;

void process_reply_record_v3(Reply reply);

int main() {
    Reply reply;
    reply.length = 300; // Length exceeds buffer size
    reply.data = malloc(reply.length);
    memset(reply.data, 'A', reply.length - 1);
    reply.data[reply.length - 1] = '\0'; // Null-terminate

    process_reply_record_v3(reply); // This should trigger the vulnerability
    free(reply.data);
    return 0;
}
