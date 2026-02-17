#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_onreadystatechange(int state) {
    char *buffer = malloc(10);
    if (state == 4) { // readyState 4 means request finished
        // Simulating a page reload without proper checks
        strcpy(buffer, "data"); // Potential buffer overflow
        printf("Buffer content: %s\n", buffer);
    }
    free(buffer);
}

int main() {
    for (int i = 0; i < 5; i++) {
        handle_onreadystatechange(4); // Trigger state change
    }
    return 0;
}
