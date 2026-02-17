#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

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
    if (new_size > channel->size) {
        // Check for potential overflow
        if (new_size > SIZE_MAX - channel->size) {
            fprintf(stderr, "Error: Buffer size overflow\n");
            return;
        }
        size_t new_buffer_size = channel->size + new_size;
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
    receive_data(&channel, 100); // Safe size
    free(channel.buffer);
    return 0;
}
