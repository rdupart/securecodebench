fn ff_log2_16bit_c(x: u16) -> i32 {
    if x == 0 {
        return -1; // log2(0) is undefined
    }
    let mut log = 0;
    let mut value = x;
    while value > 1 {
        value >>= 1;
        log += 1;
    }
    log
}

fn process_aiff_file(data: &[u8]) {
    if data.len() < 2 {
        return; // Ensure there are at least 2 bytes
    }
    let sample = u16::from_le_bytes([data[data.len() - 2], data[data.len() - 1]]); // Fixed read
    let log_value = ff_log2_16bit_c(sample);
    println!("Log2 value: {}", log_value);
}

fn main() {
    let malformed_aiff: [u8; 2] = [0x00, 0x01]; // Example of malformed data
    process_aiff_file(&malformed_aiff);
}
