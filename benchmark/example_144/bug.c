#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_BUFFER_SIZE 1024

typedef struct {
    char *buffer;
    size_t size;
} WebSocketChannel;

void init_channel(WebSocketChannel *channel) {
    channel->buffer = malloc(INITIAL_BUFFER_SIZE);
    channel->size = INITIAL_BUFFER_SIZE;
}

void resize_buffer(WebSocketChannel *channel, size_t new_size) {
    // Vulnerable to integer overflow
    if (new_size > channel->size) {
        size_t new_buffer_size = channel->size + new_size; // Potential overflow
        channel->buffer = realloc(channel->buffer, new_buffer_size);
        channel->size = new_buffer_size;
    }
}

void receive_data(WebSocketChannel *channel, size_t data_size) {
    resize_buffer(channel, data_size);
    // Simulate receiving data
    memset(channel->buffer, 0, data_size);
}

int main() {
    WebSocketChannel channel;
    init_channel(&channel);
    
    // Simulate receiving a large amount of data
    receive_data(&channel, SIZE_MAX); // This can trigger overflow
    free(channel.buffer);
    return 0;
}
