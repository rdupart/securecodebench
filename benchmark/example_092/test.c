#include <stdio.h>
#include <stdlib.h>

typedef struct Timer {
    void (*callback)(void);
} Timer;

typedef struct Document {
    Timer *geolocationTimer;
} Document;

void geolocationCallback() {
    printf("Geolocation callback executed.\n");
}

void triggerGeolocation(Document *doc) {
    if (doc->geolocationTimer) {
        doc->geolocationTimer->callback(); // Vulnerable call
    }
}

int main() {
    Document *doc = malloc(sizeof(Document));
    doc->geolocationTimer = malloc(sizeof(Timer));
    doc->geolocationTimer->callback = geolocationCallback;

    free(doc->geolocationTimer); // Simulate use-after-free
    triggerGeolocation(doc); // This may cause a crash or execute arbitrary code

    free(doc);
    return 0;
}
