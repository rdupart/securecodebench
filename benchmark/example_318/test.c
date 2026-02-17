#include <stdio.h>

int keyctl_session_to_parent(key_serial_t key);

int main() {
    key_serial_t invalid_key = -1; // Simulate an invalid key
    int result = keyctl_session_to_parent(invalid_key);
    
    if (result < 0) {
        printf("Error handled correctly: %d\n", result);
    } else {
        printf("Unexpected success: %d\n", result);
    }
    return 0;
}
