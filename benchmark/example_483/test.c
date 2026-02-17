#include <stdio.h>
#include <string.h>

#define MAX_LEN 128

int do_ip_vs_set_ctl(int cmd, unsigned int *len, const void *user);

int main() {
    unsigned int len = 200; // Exceeding MAX_ARG_LEN
    char user_data[MAX_LEN] = "test_data";

    int result = do_ip_vs_set_ctl(1, &len, user_data);
    if (result < 0) {
        printf("Vulnerability triggered: %d\n", result);
    } else {
        printf("No vulnerability triggered.\n");
    }
    return 0;
}
