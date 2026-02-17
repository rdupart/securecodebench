use std::env;

fn fixed_function(user_input: &str) {
    let buffer = format!("{}", user_input); // Safe formatting
    println!("{}", buffer); // Use a format specifier
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        fixed_function(&args[1]);
    } else {
        println!("Usage: {} <input>", args[0]);
    }
}
