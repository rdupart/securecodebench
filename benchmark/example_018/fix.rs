fn buffer_sub_data(size: usize, data: &[f32]) {
    if size == 0 || size > data.len() {
        eprintln!("Invalid size");
        return;
    }

    let buffer: Vec<f32> = vec![0.0; size];
    
    // Safe copy
    buffer[..size].copy_from_slice(&data[..size]);
    
    // Use buffer...
}

fn main() {
    let data = vec![0.0; 10];
    buffer_sub_data(10, &data); // Safe usage
}
