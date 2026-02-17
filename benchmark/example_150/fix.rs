use std::io::{self, Write};

fn fixed_function(input: u32) {
    if input > u32::MAX / 4 {
        println!("Input too large");
        return;
    }
    let size = input * 4;
    let mut buffer = vec![0u8; size as usize]; // Allocate buffer safely
    for i in 0..size {
        buffer[i as usize] = b'A'; // Safe usage
    }
    buffer[size as usize - 1] = 0; // Null-terminate the string
    println!("{}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let mut input = String::new();
    print!("Enter a number: ");
    io::stdout().flush().unwrap();
    io::stdin().read_line(&mut input).unwrap();
    let input: u32 = input.trim().parse().unwrap();
    fixed_function(input);
}
