fn process_tiff_image(tiff_data: &[u8]) {
    if tiff_data.len() < 8 {
        println!("Invalid TIFF data");
        return;
    }

    let width = u32::from_le_bytes([tiff_data[4], tiff_data[5], tiff_data[6], tiff_data[7]]);
    let height = u32::from_le_bytes([tiff_data[0], tiff_data[1], tiff_data[2], tiff_data[3]]);

    // Validate dimensions to prevent out-of-bounds access
    if width == 0 || height == 0 || width > 10000 || height > 10000 {
        println!("Invalid dimensions");
        return;
    }

    let pixel_data_size = (width * height * 4) as usize;
    let mut pixel_data = vec![0u8; pixel_data_size];

    // Safely read pixel data
    for i in 0..pixel_data_size {
        if i + 8 < tiff_data.len() {
            pixel_data[i] = tiff_data[i + 8]; // Safe access
        }
    }
}

fn main() {
    let tiff_data: [u8; 20] = [0, 0, 0, 0, 0, 0, 0, 0, 255, 0, 0, 0, 255, 255, 255, 255, 255, 255, 255, 255];
    process_tiff_image(&tiff_data);
}
