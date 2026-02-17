#include <stdlib.h>
#include <stdio.h>

typedef struct {
    int numlayers;
} tcp_t;

void trigger_vulnerability(tcp_t *l_tcp, int l_step_l) {
    // Call the vulnerable function with large values
    vulnerable_function(l_tcp, l_step_l);
}

int main() {
    tcp_t l_tcp = { .numlayers = INT_MAX }; // Set to a large number to trigger overflow
    trigger_vulnerability(&l_tcp, 2);
    return 0;
}
