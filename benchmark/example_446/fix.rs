fn bmp_to_tiff(width: u32, height: u32, data: &[u8]) {
    // Check for potential overflow before multiplication
    if width > u32::MAX / height || height > u32::MAX / 4 {
        eprintln!("Invalid dimensions: width or height too large");
        return;
    }

    let size = (width * height * 4) as usize; // Assuming 4 bytes per pixel
    let mut buffer = vec![0u8; size];

    // Simulate processing BMP data
    for i in 0..(width * height) {
        buffer[(i * 4) as usize] = data[i as usize]; // Copying data
    }

    // Use buffer...
}

fn main() {
    let width: u32 = 100; // Valid width
    let height: u32 = 1;
    let data: [u8; 4] = [255, 0, 0, 0]; // Example BMP data

    bmp_to_tiff(width, height, &data);
}
