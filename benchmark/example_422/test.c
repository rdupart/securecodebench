#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char *name;
} SystemUIActivity;

void startActivity(SystemUIActivity *activity) {
    if (activity == NULL) {
        printf("Activity is NULL\n");
        return;
    }
    printf("Starting activity: %s\n", activity->name);
}

void triggerCrash() {
    SystemUIActivity *activity = NULL; // Simulating external access leading to NULL dereference
    startActivity(activity); // This will cause a NULL pointer dereference
}

int main() {
    triggerCrash(); // This should trigger the vulnerability
    return 0;
}
