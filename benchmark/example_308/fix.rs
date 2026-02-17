fn parse_cmp_image(data: &[u8]) {
    if data.len() < 4 {
        println!("Invalid image length");
        return;
    }

    // Read the header that specifies the size of an image
    let image_size = u32::from_le_bytes([data[0], data[1], data[2], data[3]]);
    
    // Check for underflow and ensure image_size is not larger than length
    if image_size as usize > data.len() || image_size < 0 {
        println!("Invalid image size");
        return;
    }

    // Safe calculation for buffer size
    let buffer_size = data.len() - image_size as usize;
    if buffer_size > data.len() {
        println!("Buffer size calculation error");
        return;
    }

    let buffer = vec![0u8; buffer_size]; // Allocate buffer safely

    // Process the image data
    // (omitted for brevity)
}

fn main() {
    let cmp_image: [u8; 4] = [0xFF, 0xFF, 0xFF, 0xFF]; // Example of a crafted image
    parse_cmp_image(&cmp_image);
}
