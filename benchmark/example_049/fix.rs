fn process_u3d_data(data: &[u8]) {
    if data.len() < 4 {
        return; // Not enough data
    }

    let mesh_count = u32::from_le_bytes(data[0..4].try_into().unwrap()) as usize;
    let mesh_count = if mesh_count > 10 { 10 } else { mesh_count };

    let meshes: Vec<u8> = data[4..4 + mesh_count * 256].to_vec(); // Safe copy
}

fn main() {
    let mut data = vec![0u8; 1024];
    let count: u32 = 15; // This should be capped
    data[0..4].copy_from_slice(&count.to_le_bytes());

    process_u3d_data(&data);
}
