struct Buffer {
    data: Option<String>,
}

impl Buffer {
    fn process(&mut self) {
        if let Some(ref data) = self.data {
            println!("Processing: {}", data);
            self.data = None; // Prevent use-after-free
        }
    }
}

fn main() {
    let mut buf = Buffer {
        data: Some("Hello, World!".to_string()),
    };

    buf.process();

    // Safe to check if data is still accessible
    match buf.data {
        Some(ref data) => println!("Data after free: {}", data),
        None => println!("Buffer data has been freed."),
    }
}
