#include <stdio.h>
#include <stdlib.h>

void trigger_vulnerability() {
    // This function will call the vulnerable code
    process_image("nonexistent.jpg"); // Trigger the realloc failure
}

int main() {
    trigger_vulnerability();
    return 0;
}
