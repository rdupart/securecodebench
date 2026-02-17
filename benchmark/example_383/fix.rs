use std::env;

fn getnum(input: &str) {
    let num: i64 = match input.parse() {
        Ok(n) if n >= 0 && n <= 9 => n,
        _ => {
            eprintln!("Invalid number: {}", input);
            return;
        }
    };

    let mut buffer = vec![0u8; 10];
    
    for i in 0..num {
        buffer[i as usize] = b'A'; // Safe as num is validated
    }

    println!("Buffer content: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <number>", args[0]);
        return;
    }
    getnum(&args[1]);
}
