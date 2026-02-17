fn phar_fix_filepath(path: &str) {
    const BUFFER_SIZE: usize = 256;
    let len = path.len();

    // Proper bounds checking to prevent buffer overflow
    if len >= BUFFER_SIZE {
        println!("Path too long");
        return;
    }

    // Safe copy using a fixed-size buffer
    let mut buffer = [0u8; BUFFER_SIZE];
    buffer[..len].copy_from_slice(path.as_bytes());
    println!("Fixed path: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        phar_fix_filepath(&args[1]);
    }
}
