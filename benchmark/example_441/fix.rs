use std::env;

fn process_request(header: &str) {
    let buffer = format!("{}", header); // Safe: format string is constant
    println!("{}", buffer); // Safe output
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <header>", args[0]);
        std::process::exit(1);
    }
    process_request(&args[1]);
}
