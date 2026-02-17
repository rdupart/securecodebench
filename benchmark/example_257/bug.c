#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int *buffer;
} DisplayDriver;

void initialize_driver(DisplayDriver *driver) {
    driver->buffer = malloc(1024);
}

void free_driver(DisplayDriver *driver) {
    free(driver->buffer);
    free(driver->buffer); // Double free vulnerability
}

int main() {
    DisplayDriver *driver = malloc(sizeof(DisplayDriver));
    initialize_driver(driver);
    free_driver(driver);
    free(driver); // Freeing the driver itself
    return 0;
}
