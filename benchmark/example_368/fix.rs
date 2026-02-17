fn packet_hexdump(data: &[u8]) {
    if data.is_empty() {
        return; // Prevent processing if data is empty
    }

    for (i, &byte) in data.iter().enumerate() {
        if i % 16 == 0 {
            println!();
        }
        print!("{:02x} ", byte);
    }
    println!();
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <data>");
    let data = input.as_bytes();
    packet_hexdump(data); // Safe: only reads the allocated buffer
}
