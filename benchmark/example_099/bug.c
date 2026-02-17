#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
} CMarkup;

void onPropertyChange(CMarkup *markup) {
    printf("Property changed: %s\n", markup->data);
}

void freeMarkup(CMarkup *markup) {
    free(markup->data);
    free(markup);
}

void processMarkup() {
    CMarkup *markup = (CMarkup *)malloc(sizeof(CMarkup));
    markup->data = (char *)malloc(100);
    strcpy(markup->data, "Initial data");

    // Simulating a property change event
    onPropertyChange(markup);

    // Freeing the markup object
    freeMarkup(markup);

    // Use-after-free vulnerability: accessing freed memory
    printf("After free: %s\n", markup->data); // This is unsafe
}

int main() {
    processMarkup();
    return 0;
}
