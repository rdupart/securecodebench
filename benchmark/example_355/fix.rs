fn process_input(input: Option<&str>) {
    let mut buffer = [0u8; 10];
    
    match input {
        Some(s) if !s.is_empty() => {
            let bytes = s.as_bytes();
            let len = bytes.len().min(buffer.len() - 1);
            buffer[..len].copy_from_slice(&bytes[..len]);
            buffer[len] = 0; // Ensure null termination
            println!("Processed input: {:?}", String::from_utf8_lossy(&buffer));
        },
        _ => {
            println!("Invalid input.");
        }
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        process_input(Some(&args[1]));
    } else {
        println!("No input provided.");
    }
}
