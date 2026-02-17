fn process_auth_challenge(challenge: &str) {
    const SIR_MAC_AUTH_CHALLENGE_LENGTH: usize = 128;

    // Fixed: check the length of the challenge before copying
    if challenge.len() >= SIR_MAC_AUTH_CHALLENGE_LENGTH {
        eprintln!("Challenge too long");
        return;
    }

    let buffer: [u8; SIR_MAC_AUTH_CHALLENGE_LENGTH] = [0; SIR_MAC_AUTH_CHALLENGE_LENGTH];
    let challenge_bytes = challenge.as_bytes();
    
    buffer[..challenge_bytes.len()].copy_from_slice(challenge_bytes);
    
    println!("Processed challenge: {}", std::str::from_utf8(&buffer).unwrap());
}

fn main() {
    let long_challenge = "A".repeat(252); // Create a long challenge
    process_auth_challenge(&long_challenge);
}
