fn handle_onreadystatechange(state: i32) {
    let buffer_size = 20;
    let mut buffer = vec![0u8; buffer_size]; // Allocate a safe buffer
    if state == 4 { // readyState 4 means request finished
        let data = b"data"; // Data to copy
        let len = std::cmp::min(data.len(), buffer_size - 1);
        buffer[..len].copy_from_slice(&data[..len]); // Safe copy
        buffer[len] = 0; // Ensure null termination
        println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
    }
}

fn main() {
    for _ in 0..5 {
        handle_onreadystatechange(4); // Trigger state change
    }
}
