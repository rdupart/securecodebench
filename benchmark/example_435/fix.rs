use std::env;

fn safe_unpack(input: &str) {
    let buffer = format!("{}", input); // Safe formatting
    println!("Unpacked data: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input_string>", args[0]);
        std::process::exit(1);
    }
    safe_unpack(&args[1]);
}
