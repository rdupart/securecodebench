fn handle_mxit_message(message: &str) {
    let mut buffer = [0u8; 64];
    
    // Safe copy with bounds checking
    let bytes = message.as_bytes();
    let len = std::cmp::min(bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = b'\0'; // Null-terminate

    // Convert back to string and use the buffer safely
    let processed_message = String::from_utf8_lossy(&buffer);
    println!("Processed message: {}", processed_message);
}

fn main() {
    // Simulating a crafted message that exceeds buffer size
    let crafted_message = "This is a crafted message that exceeds the buffer size and causes overflow.";
    handle_mxit_message(crafted_message);
}
