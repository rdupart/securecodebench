fn process_request(url: &str) {
    let buffer = url.to_string(); // Safe handling of the URL

    // Simulate processing the request
    println!("Processing URL: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        process_request(&args[1]);
    }
}
