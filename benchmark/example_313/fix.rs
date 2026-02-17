fn safe_function(size: i32) {
    if size <= 0 {
        println!("Invalid size");
        return;
    }

    let allocation_size = size - 1;
    if allocation_size <= 0 {
        println!("Invalid allocation size");
        return;
    }

    let buffer = vec![0u8; allocation_size as usize]; // Safe allocation

    // Fill the buffer safely
    for byte in buffer.iter_mut() {
        *byte = b'A';
    }

    println!("Buffer allocated and filled");
}

fn main() {
    safe_function(5); // Safe call
}
