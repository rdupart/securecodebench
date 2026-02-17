struct Certificate {
    data: Option<String>,
}

impl Certificate {
    fn process(&mut self) {
        if let Some(ref data) = self.data {
            println!("Processing certificate data: {}", data);
        }

        // Properly handle memory to avoid double free
        self.data.take(); // Prevent double free
    }
}

fn main() {
    let mut cert = Certificate {
        data: Some("Sample Certificate Data".to_string()),
    };

    cert.process();
    // No need to free manually in Rust; it will be dropped automatically
}
