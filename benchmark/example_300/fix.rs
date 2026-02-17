fn csr_update_fils_params_rso(key_length: i32) {
    // Validate key_length to prevent underflow
    if key_length < 0 {
        println!("Invalid key length: {}", key_length);
        return; // Early exit on invalid input
    }

    let buffer_size = (key_length as usize).checked_add(256).expect("Overflow occurred");
    let mut buffer = vec![0u8; buffer_size]; // Safe allocation
    println!("Buffer allocated with size: {}", buffer_size);
}

fn main() {
    csr_update_fils_params_rso(-10); // No longer triggers vulnerability
}
