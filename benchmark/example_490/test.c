#include <stdio.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_MAX_LEN 32

struct network_info {
    char ssid[SSID_MAX_LEN];
};

void hdd_ext_scan_passpoint_fill_network_list(struct network_info *networks, int count);

int main() {
    struct network_info networks[MAX_NETWORKS + 1]; // One more than allowed
    for (int i = 0; i < MAX_NETWORKS + 1; i++) {
        snprintf(networks[i].ssid, SSID_MAX_LEN, "Network_%d", i);
    }

    hdd_ext_scan_passpoint_fill_network_list(networks, MAX_NETWORKS + 1); // Trigger overflow
    return 0;
}
