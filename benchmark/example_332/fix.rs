use std::env;

fn cmd_keywords(keywords: &str) {
    let buffer = format!("{}", keywords); // Safe formatting
    println!("{}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <keywords>", args[0]);
        std::process::exit(1);
    }
    cmd_keywords(&args[1]);
}
