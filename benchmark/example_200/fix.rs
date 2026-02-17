use std::env;

fn process_data(input: &str) {
    let buffer_size = 64;
    let mut buffer = String::with_capacity(buffer_size);
    // Safe copy with length check
    if input.len() < buffer_size {
        buffer.push_str(input);
    } else {
        panic!("Input too long");
    }
    println!("Processed data: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    process_data(&args[1]);
}
