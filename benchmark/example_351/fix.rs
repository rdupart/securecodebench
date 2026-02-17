fn safe_function(input: &str) {
    let mut buffer = String::new();
    // Limit the input length to avoid overflow
    let input_to_add = &input[..input.len().min(63 - buffer.len())];
    buffer.push_str(input_to_add);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        safe_function(&args[1]);
    }
}
