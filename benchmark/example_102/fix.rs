struct Buffer {
    data: Option<String>,
}

fn process_buffer(buf: &mut Buffer) {
    if let Some(data) = buf.data.take() {
        println!("Processing: {}", data);
        // Data is dropped here, preventing use-after-free
    }
}

fn main() {
    let mut buf = Buffer {
        data: Some("Hello, World!".to_string()),
    };

    process_buffer(&mut buf);
    
    // Check if data is None before accessing
    if buf.data.is_none() {
        println!("Buffer data has been freed.");
    }
}
