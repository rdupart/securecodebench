#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} CMarkup;

void onPropertyChange(CMarkup *markup) {
    if (markup && markup->data) {
        printf("Property changed: %s\n", markup->data);
    }
}

void freeMarkup(CMarkup *markup) {
    if (markup) {
        free(markup->data);
        free(markup);
    }
}

void processMarkup() {
    CMarkup *markup = (CMarkup *)malloc(sizeof(CMarkup));
    markup->data = (char *)malloc(100);
    strcpy(markup->data, "Initial data");

    // Simulating a property change event
    onPropertyChange(markup);

    // Freeing the markup object
    freeMarkup(markup);

    // Avoiding use-after-free by not accessing freed memory
    // printf("After free: %s\n", markup->data); // This line is removed
}

int main() {
    processMarkup();
    return 0;
}
