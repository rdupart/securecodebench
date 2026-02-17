fn process_sip_message(message: &str) {
    let message_length = message.len();

    // Fixed: Check for overflow before allocating memory
    if message_length > 1024 {
        println!("SIP message too long");
        return;
    }

    // Safe allocation and copying
    let buffer = message.to_string();
    println!("Processed SIP message: {}", buffer);
}

fn main() {
    let sip_message = "A".repeat(1024); // Correct size
    process_sip_message(&sip_message);
}
