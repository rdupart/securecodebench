use std::env;

fn log_message(message: &str) {
    // Fixed: Use format string to prevent format string vulnerability
    let formatted_message = format!("{}", message);
    println!("{}", formatted_message);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <message>", args[0]);
        std::process::exit(1);
    }
    log_message(&args[1]);
}
