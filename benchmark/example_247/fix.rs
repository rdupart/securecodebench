use std::env;

fn fixed_function(input: &str) {
    let mut buffer = String::new();
    // Limit the input length to prevent overflow
    if input.len() > 255 {
        panic!("Input too long");
    }
    buffer.push_str(input);
    println!("Buffer content: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    fixed_function(&args[1]);
}
