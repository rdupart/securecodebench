fn fmt_okt_load_song(plen: u32) -> Result<(), &'static str> {
    if plen > 0xFFFF {
        return Err("Invalid plen: too large"); // Early return to prevent underflow
    }
    let size = 0x10000 - plen;
    let buffer = vec![0u8; size as usize]; // Safe allocation
    // Process the buffer...
    Ok(())
}

fn main() {
    let plen: u32 = 0x10000; // Example of a large plen
    let _ = fmt_okt_load_song(plen);
}
