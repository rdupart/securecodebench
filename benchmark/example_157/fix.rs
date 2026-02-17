use std::env;

fn print_url(url: &str) {
    let buffer = format!("{}", url); // Safe formatting
    println!("{}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <ipp-url>", args[0]);
        std::process::exit(1);
    }
    print_url(&args[1]);
}
