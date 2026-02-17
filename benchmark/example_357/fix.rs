fn process_input(input: &str) {
    let buffer_size = 10;
    // Fixed: Check for empty input and limit input size
    if input.is_empty() || input.len() >= buffer_size {
        eprintln!("Invalid input");
        return;
    }
    let buffer: String = input.chars().take(buffer_size - 1).collect();
    println!("Processed input: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    process_input(&args[1]);
}
