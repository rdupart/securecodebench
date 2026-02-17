fn read_data(bmp_data: &[u8]) {
    if bmp_data.len() < 54 {
        // BMP header is at least 54 bytes
        return;
    }

    let width = u32::from_le_bytes(bmp_data[18..22].try_into().unwrap());
    let height = u32::from_le_bytes(bmp_data[22..26].try_into().unwrap());
    let row_size = ((width * 3 + 3) & !3) as usize; // Row size must be a multiple of 4
    let data_size = row_size * height as usize;

    if bmp_data.len() < data_size + 54 {
        // Prevent buffer overflow by checking the total size
        return;
    }

    let image_data = &bmp_data[54..54 + data_size];
    // Process image_data as needed
}

fn main() {
    // Simulate reading a BMP file
    let bmp_data = vec![0u8; 100]; // Sufficient size to avoid overflow
    read_data(&bmp_data);
}
