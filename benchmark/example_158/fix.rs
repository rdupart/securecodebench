use std::env;

fn safe_string_read(input: &str) {
    let buffer = format!("{}", input); // Safe formatting
    println!("{}", buffer); // Print the buffer safely
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        safe_string_read(&args[1]);
    }
}
