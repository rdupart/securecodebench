#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_onreadystatechange(int state) {
    char *buffer = malloc(10);
    if (state == 4) { // readyState 4 means request finished
        strcpy(buffer, "data"); // Vulnerable to buffer overflow
        printf("Buffer content: %s\n", buffer);
    }
    free(buffer);
}

int main() {
    handle_onreadystatechange(4); // Trigger state change
    return 0;
}
