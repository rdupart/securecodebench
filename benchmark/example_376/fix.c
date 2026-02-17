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

void disconnect(Map **map) {
    // Properly handle the map pointer to avoid use-after-free
    free((*map)->data);
    free(*map);
    *map = NULL; // Prevent dangling pointer
}

void process_map() {
    Map *map = malloc(sizeof(Map));
    map->data = malloc(100);
    strcpy(map->data, "Map Data");

    send_map(map);
    disconnect(&map);

    // Check if map is NULL before accessing
    if (map) {
        printf("Map data after disconnect: %s\n", map->data); // Safe access
    } else {
        printf("Map has been disconnected.\n");
    }
}

int main() {
    process_map();
    return 0;
}
