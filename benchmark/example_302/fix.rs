fn parse_jpeg(data: &[u8]) {
    let header_size = 10; // Assume a fixed header size
    if data.len() < header_size {
        println!("Error: Data too short");
        return;
    }

    let img_length = data[header_size - 1] as usize; // Read length from JPEG data
    if img_length < 5 {
        println!("Error: Invalid image length");
        return; // Prevent underflow
    }
    let img_length = img_length - 5;

    // Check for buffer overflow
    if img_length > 100 {
        println!("Error: Image length exceeds buffer size");
        return;
    }

    let mut buffer = [0u8; 100];
    buffer[..img_length].copy_from_slice(&data[header_size..header_size + img_length]);
}

fn main() {
    let jpeg_data: [u8; 10] = [0; 10];
    parse_jpeg(&jpeg_data);
}
