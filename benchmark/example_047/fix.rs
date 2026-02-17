fn process_bmp_data(data: &[u8]) {
    if data.len() < 54 {
        return; // Not enough data for a valid BMP
    }

    let width = u32::from_le_bytes(data[18..22].try_into().unwrap());
    let height = u32::from_le_bytes(data[22..26].try_into().unwrap());

    // Validate width and height to prevent out-of-bounds access
    if width == 0 || height == 0 || width > 10_000 || height > 10_000 {
        return; // Invalid dimensions
    }

    let pixel_data_size = (width * height * 3) as usize; // Assuming 24 bits per pixel
    if data.len() < 54 + pixel_data_size {
        return; // Not enough data for pixel data
    }

    let pixels = &data[54..54 + pixel_data_size]; // Safe slice
    // Use pixel data (omitted for brevity)
}

fn main() {
    let bmp_data = vec![0u8; 54 + 100]; // Sufficient data
    process_bmp_data(&bmp_data);
}
