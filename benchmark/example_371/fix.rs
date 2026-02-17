fn mp_check(data: &[u8]) -> Result<(), &'static str> {
    if data.len() < 2 {
        return Err("Not enough data");
    }

    let map_size = ((data[0] as u16) << 8) | (data[1] as u16);

    // Corrected return value check
    if (map_size * 2 + 2) as usize > data.len() {
        return Err("Buffer overflow detected");
    }

    Ok(())
}

fn main() {
    let packet: [u8; 2] = [0x80, 0x01]; // Example packet
    match mp_check(&packet) {
        Ok(_) => println!("Check result: success"),
        Err(e) => println!("Check result: {}", e),
    }
}
