#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Timer {
    void (*callback)(void);
} Timer;

typedef struct Document {
    Timer *geolocationTimer;
} Document;

void deleteDocument(Document *doc) {
    if (doc->geolocationTimer) {
        free(doc->geolocationTimer);
        doc->geolocationTimer = NULL; // Properly nullify the pointer
    }
}

void triggerGeolocation(Document *doc) {
    if (doc->geolocationTimer) {
        doc->geolocationTimer->callback(); // Safe to call if not NULL
    }
}

void geolocationCallback() {
    printf("Geolocation callback executed.\n");
}

int main() {
    Document *doc = malloc(sizeof(Document));
    doc->geolocationTimer = malloc(sizeof(Timer));
    doc->geolocationTimer->callback = geolocationCallback;

    deleteDocument(doc); // Document is deleted, timer is freed and nullified
    triggerGeolocation(doc); // Safe, will not execute callback

    free(doc);
    return 0;
}
