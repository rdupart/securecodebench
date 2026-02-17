use std::io;

fn process_data(size: usize) {
    // Check for potential overflow
    if size > usize::MAX / 4 {
        panic!("Invalid size: {}", size);
    }

    let buffer_size = size * 4; // Assume each element is 4 bytes
    let mut buffer: Vec<i32> = vec![0; buffer_size / 4];

    // Simulate processing data
    for i in 0..size {
        buffer[i] = i as i32; // Safe now
    }
}

fn main() {
    let mut input = String::new();
    println!("Enter size: ");
    io::stdin().read_line(&mut input).expect("Failed to read line");
    let size: usize = input.trim().parse().expect("Please enter a number");
    process_data(size);
}
