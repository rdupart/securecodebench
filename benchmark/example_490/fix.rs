struct NetworkInfo {
    ssid: String,
}

fn hdd_ext_scan_passpoint_fill_network_list(networks: &[NetworkInfo]) {
    const MAX_NETWORKS: usize = 100;
    const SSID_MAX_LEN: usize = 32;

    let count = networks.len().min(MAX_NETWORKS);
    let mut buffer = vec![0u8; count * SSID_MAX_LEN + 1];

    for i in 0..count {
        let ssid_bytes = networks[i].ssid.as_bytes();
        let len = ssid_bytes.len().min(SSID_MAX_LEN);
        buffer[i * SSID_MAX_LEN..i * SSID_MAX_LEN + len].copy_from_slice(&ssid_bytes[..len]);
        buffer[i * SSID_MAX_LEN + SSID_MAX_LEN - 1] = 0; // Null-terminate
    }

    // Use buffer...
}
