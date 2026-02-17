fn read_ext4_filesystem(buffer: &mut [u8], size: usize) {
    let offset = 0;

    // Ensure size does not exceed buffer length
    let safe_size = if size > buffer.len() {
        buffer.len()
    } else {
        size
    };

    // Copy data safely
    buffer[offset..safe_size].copy_from_slice(&buffer[offset..safe_size]);
}

fn main() {
    let mut buffer = vec![0u8; 1024];
    read_ext4_filesystem(&mut buffer, 2048); // Now safely handled
}
