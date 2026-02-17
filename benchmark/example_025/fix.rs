use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

const MAX_KEY_SIZE: usize = 256;

fn process_key_file(filename: &str) -> io::Result<()> {
    let file = File::open(filename)?;
    let reader = io::BufReader::new(file);

    for line in reader.lines() {
        let key = line?;
        if key.len() >= MAX_KEY_SIZE {
            eprintln!("Key too long, potential overflow avoided.");
            break;
        }
        // Process the key (safe operations)
        println!("Processing key: {}", key);
    }
    Ok(())
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <key_file>", args[0]);
        std::process::exit(1);
    }
    if let Err(e) = process_key_file(&args[1]) {
        eprintln!("Error: {}", e);
    }
}
