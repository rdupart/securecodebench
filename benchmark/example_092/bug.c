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
        doc->geolocationTimer = NULL; // Simulating use-after-free vulnerability
    }
}

void triggerGeolocation(Document *doc) {
    if (doc->geolocationTimer) {
        doc->geolocationTimer->callback(); // Use-after-free occurs here
    }
}

void geolocationCallback() {
    printf("Geolocation callback executed.\n");
}

int main() {
    Document *doc = malloc(sizeof(Document));
    doc->geolocationTimer = malloc(sizeof(Timer));
    doc->geolocationTimer->callback = geolocationCallback;

    deleteDocument(doc); // Document is deleted, but timer is still referenced
    triggerGeolocation(doc); // This may cause a crash or execute arbitrary code

    free(doc);
    return 0;
}
