fn handle_request(request_size: u32) {
    let buffer_size: usize = 1024; // fixed buffer size
    let mut buffer = vec![0u8; buffer_size];

    // Proper check to prevent underflow
    let safe_request_size = if request_size > buffer_size as u32 {
        u32::MAX // set to maximum to avoid underflow
    } else {
        request_size
    };

    // Ensure we do not write beyond the buffer size
    for i in 0..safe_request_size.min(buffer_size as u32) {
        buffer[i as usize] = 0; // safe write
    }
}

fn main() {
    handle_request(1000); // Example request
}
