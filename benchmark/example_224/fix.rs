fn read_audio_data(length: usize) {
    const BUFFER_SIZE: usize = 256;
    let mut buffer = vec![0u8; BUFFER_SIZE];

    // Ensure length does not exceed BUFFER_SIZE
    let safe_length = if length > BUFFER_SIZE { BUFFER_SIZE } else { length };

    // Simulating reading audio data into the buffer
    buffer[..safe_length].copy_from_slice(&b"AudioData"[..safe_length]);

    // Convert to a string and print
    let audio_data = String::from_utf8_lossy(&buffer[..safe_length]);
    println!("Audio data read: {}", audio_data);
}

fn main() {
    let length = 300; // Simulating an overflow condition
    read_audio_data(length);
}
