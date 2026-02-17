#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void formSetVlanPolicy(char *qvlan_truck_port) {
    char buffer[32]; // Fixed-size buffer
    // Proper bounds checking to prevent buffer overflow
    if (strlen(qvlan_truck_port) >= sizeof(buffer)) {
        fprintf(stderr, "Input too long!\n");
        return;
    }
    strcpy(buffer, qvlan_truck_port);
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
