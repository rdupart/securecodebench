struct Reply {
    length: usize,
    data: Vec<u8>,
}

fn process_reply_record_v3(reply: Reply) {
    // Fixed: Check for the length of reply.data
    if reply.length > 255 {
        eprintln!("Error: reply.data length exceeds buffer size");
        return;
    }

    let buffer: Vec<u8> = reply.data.iter().take(reply.length).cloned().collect();
    let processed_reply = String::from_utf8_lossy(&buffer);
    println!("Processed reply: {}", processed_reply);
}

fn main() {
    let reply = Reply {
        length: 10, // Safe length
        data: vec![b'A'; 10], // Fill with 'A'
    };

    process_reply_record_v3(reply);
}
