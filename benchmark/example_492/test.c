#include <stdio.h>
#include <string.h>

struct wifi_cmd {
    int cmd_id;
    char data[256];
};

void process_wifi_command(struct wifi_cmd *cmd);

int main() {
    struct wifi_cmd cmd;
    cmd.cmd_id = 300; // Exceeds MAX_DATA_SIZE, triggers vulnerability
    memset(cmd.data, 'A', sizeof(cmd.data)); // Fill with data

    process_wifi_command(&cmd); // Call vulnerable function
    return 0;
}
