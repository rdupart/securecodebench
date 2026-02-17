fn mp4_eia608_convert(data: &[u8]) {
    if data.len() < 4 {
        return; // Not enough data
    }

    // Correctly handle the size to prevent underflow
    let output_size = data.len() - 4;
    if output_size > data.len() {
        return; // Prevent underflow
    }

    let output: Vec<u8> = Vec::with_capacity(output_size);
    let mut output = output;

    // Copying data safely
    for &byte in &data[0..output_size] {
        output.push(byte);
    }

    // Use output...
}

fn main() {
    let data: [u8; 4] = [0, 1, 2, 3];
    mp4_eia608_convert(&data[0..3]); // Safe now
}
