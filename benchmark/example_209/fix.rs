use std::env;

fn log_message(message: &str) {
    let buffer_size = 256;
    let mut buffer = String::with_capacity(buffer_size);
    
    // Safely format the message into the buffer
    if message.len() < buffer_size {
        buffer.push_str(message);
    } else {
        panic!("Message too long");
    }
    
    println!("Log: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <message>", args[0]);
        std::process::exit(1);
    }
    log_message(&args[1]);
}
