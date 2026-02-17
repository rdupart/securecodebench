use std::env;

fn fixed_function(input: &str) {
    let buffer = format!("{}", input); // Safe formatting
    println!("{}", buffer); // Safe output
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    fixed_function(&args[1]);
}
