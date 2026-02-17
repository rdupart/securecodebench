use std::io;

fn handle_request(request: &str) {
    const BUFFER_SIZE: usize = 256;

    // Properly check the length of the request to prevent buffer overflow
    if request.len() >= BUFFER_SIZE {
        eprintln!("Error: Request too long");
        return;
    }

    let buffer: String = request.to_string();
    println!("Request handled: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        println!("Usage: {} <http_request>", args[0]);
        return;
    }

    handle_request(&args[1]);
}
