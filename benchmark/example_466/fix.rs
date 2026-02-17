use std::env;

fn process_qossetting(input: &str) {
    let buffer: String = input.chars().take(255).collect(); // Limit to 255 chars
    println!("QoS Setting: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <QoS setting>", args[0]);
        std::process::exit(1);
    }
    process_qossetting(&args[1]);
}
