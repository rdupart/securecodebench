#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Map;

void send_map(Map *map) {
    // Simulate sending map data over the network
    printf("Sending map data: %s\n", map->data);
}

void disconnect(Map *map) {
    // Simulate abrupt disconnection
    free(map->data);  // Use-after-free vulnerability
}

void process_map() {
    Map *map = malloc(sizeof(Map));
    map->data = malloc(100);
    strcpy(map->data, "Map Data");

    send_map(map);
    disconnect(map);

    // Use-after-free occurs here
    printf("Map data after disconnect: %s\n", map->data); // Invalid read
    free(map);
}

int main() {
    process_map();
    return 0;
}
