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

fn example() {
    let mut buf = Buffer {
        data: Some(String::from("Hello, World!")),
    };

    buf.process();
    
    // Safely check if data is None after processing
    if let Some(data) = buf.data {
        println!("Data after free: {}", data); // Safe access
    } else {
        println!("Data has been freed.");
    }
}

fn main() {
    example();
}
