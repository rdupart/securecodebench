fn process_jpeg2000_data(data: &[u8]) {
    // Prevent buffer overflow by checking size
    if data.len() > 100 {
        eprintln!("Input size too large!");
        return; // Prevent buffer overflow
    }

    let mut buffer = vec![0u8; 101]; // Allocate enough space for null-termination
    buffer[..data.len()].copy_from_slice(data);
    buffer[data.len()] = 0; // Null-terminate the string

    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Simulating safe JPEG 2000 data
    let safe_data = vec![b'A'; 99]; // Safe size

    // Call the fixed function
    process_jpeg2000_data(&safe_data);
}
