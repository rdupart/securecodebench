fn handle_heartbeat(payload: &[u8]) {
    if payload.len() > 16 {
        eprintln!("Payload length exceeds maximum allowed");
        return;
    }

    let buffer_length = payload.len() + 3; // Correct length calculation
    let mut buffer = vec![0u8; buffer_length];

    // Safely copy data into the buffer
    buffer[..payload.len()].copy_from_slice(payload);

    // Process the buffer (omitted for brevity)
    println!("Processed heartbeat: {:?}", buffer);
}

fn main() {
    let payload: &[u8] = b"Hello"; // Example payload
    handle_heartbeat(&payload[0..5]); // Correct length passed
}
