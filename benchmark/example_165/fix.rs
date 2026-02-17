fn conio_writestr(input: &str) {
    let mut buffer = [0u8; 256];
    // Safe format string usage
    let formatted = format!("{}", input);
    let bytes = formatted.as_bytes();
    buffer[..bytes.len()].copy_from_slice(bytes);
    println!("{}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Simulating an attacker input
    let attacker_input = "Safe input";
    conio_writestr(attacker_input);
}
