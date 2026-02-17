use std::io;

fn safe_function(size: usize) {
    // Check for potential overflow
    if size > usize::MAX - 10 {
        eprintln!("Size is too large, potential overflow!");
        return;
    }

    let index = size + 10;
    let mut array = vec![0; index]; // Safe allocation

    // Safe loop condition
    for i in 0..index {
        array[i] = i; // Safe access
    }
}

fn main() {
    let mut input = String::new();
    io::stdin().read_line(&mut input).unwrap();
    let size: usize = input.trim().parse().unwrap();
    safe_function(size);
}
