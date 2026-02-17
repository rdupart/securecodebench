#include <stdio.h>
#include <stdlib.h>

struct multicast_table {
    int some_field;
};

struct net_bridge {
    struct multicast_table *mcast_table;
};

void br_mdb_ip_get(struct net_bridge *br) {
    if (br->mcast_table->some_field == 0) {
        printf("Accessing multicast table\n");
    }
}

int main() {
    struct net_bridge br;
    br.mcast_table = NULL; // Simulate the vulnerability

    // This will cause a NULL pointer dereference
    br_mdb_ip_get(&br);
    return 0;
}
