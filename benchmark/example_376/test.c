#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} Map;

void send_map(Map *map) {
    printf("Sending map data: %s\n", map->data);
}

void disconnect(Map *map) {
    free(map->data);  // Simulate abrupt disconnection
}

void process_map() {
    Map *map = malloc(sizeof(Map));
    map->data = malloc(100);
    strcpy(map->data, "Map Data");

    send_map(map);
    disconnect(map);

    // Attempt to access freed memory
    printf("Map data after disconnect: %s\n", map->data); // Vulnerable access
}

int main() {
    process_map();
    return 0;
}
