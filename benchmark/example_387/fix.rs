fn parse8BIM(data: &[u8]) {
    if data.len() < 8 {
        return; // Not enough data
    }

    let chunk_size = u64::from_le_bytes(data[4..12].try_into().unwrap());
    if chunk_size == 0 || chunk_size > (data.len() - 8) as u64 {
        return; // Invalid chunk size
    }

    let buffer = &data[8..(8 + chunk_size as usize)];
    // Process buffer...
}

fn main() {
    let data: [u8; 16] = [0; 16];
    parse8BIM(&data);
}
