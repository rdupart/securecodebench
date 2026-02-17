fn process_mpeg4_data(data: &[u8]) {
    let length = if data.len() > 1024 { 1024 } else { data.len() };
    let buffer: Vec<u8> = data.iter().take(length).cloned().collect();
    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let crafted_data = vec![b'A'; 2048]; // Simulating crafted MPEG-4 data
    process_mpeg4_data(&crafted_data); // Safe now
}
