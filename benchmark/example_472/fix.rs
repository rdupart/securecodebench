use std::env;

fn safe_function(input: &str) {
    let buffer_size = 10;
    // Use a limited length slice to prevent overflow
    let buffer: String = input.chars().take(buffer_size).collect();
    println!("Buffer content: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        safe_function(&args[1]);
    } else {
        println!("Usage: {} <input>", args[0]);
    }
}
