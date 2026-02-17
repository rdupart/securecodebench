use std::ptr;

const MAX_DATA_SIZE: usize = 256;

struct WifiCmd {
    cmd_id: usize,
    data: [u8; MAX_DATA_SIZE],
}

fn process_wifi_command(cmd: &WifiCmd) {
    let data_length = cmd.cmd_id;

    // Fix: Ensure data_length does not exceed MAX_DATA_SIZE
    if data_length == 0 || data_length > MAX_DATA_SIZE {
        return; // Invalid length, return early
    }

    let buffer = vec![0u8; data_length]; // Safe allocation

    // Simulate copying data (assuming safe context)
    buffer.copy_from_slice(&cmd.data[..data_length]);

    // Process the buffer...
}
