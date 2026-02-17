#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void formSetVlanPolicy(char *qvlan_truck_port) {
    char buffer[32]; // Fixed-size buffer
    // Vulnerability: No bounds checking on the input
    strcpy(buffer, qvlan_truck_port); // Potential buffer overflow
    printf("VLAN Policy set: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <qvlan_truck_port>\n", argv[0]);
        return 1;
    }
    formSetVlanPolicy(argv[1]);
    return 0;
}
