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
    free(driver->buffer); // Attempting to double free
}

int main() {
    DisplayDriver *driver = malloc(sizeof(DisplayDriver));
    initialize_driver(driver);
    free_driver(driver); // This will trigger the vulnerability
    free(driver); // Freeing the driver itself
    return 0;
}
