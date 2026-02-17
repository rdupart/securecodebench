#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char *name;
} SystemUIActivity;

void startActivity(SystemUIActivity *activity) {
    if (activity == NULL) {
        printf("Activity is NULL, cannot start.\n");
        return;
    }
    printf("Starting activity: %s\n", activity->name);
}

void triggerCrash() {
    SystemUIActivity *activity = NULL; // Simulating external access
    // Properly handle the case where activity might be NULL
    if (activity == NULL) {
        printf("Error: Attempted to start a NULL activity.\n");
        return;
    }
    startActivity(activity);
}

int main() {
    triggerCrash();
    return 0;
}
