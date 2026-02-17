fn process_data(size: usize) {
    // Check for potential integer overflow
    if size == 0 || size > usize::MAX / std::mem::size_of::<i32>() {
        println!("Invalid size");
        return;
    }

    let buffer: Vec<i32> = vec![0; size];
    
    // Fill the buffer with data
    for i in 0..size {
        buffer[i] = i as i32;
    }

    // Print the buffer
    for &value in &buffer {
        print!("{} ", value);
    }
    println!();
}

fn main() {
    // Safe input
    process_data(100);
}
