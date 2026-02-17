fn process_document(input: &str) {
    let buffer: &str = &input[..input.len().min(255)]; // Limit input length
    println!("Processed document: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <document>", args[0]);
        std::process::exit(1);
    }
    process_document(&args[1]);
}
