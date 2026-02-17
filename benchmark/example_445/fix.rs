struct PongRequest {
    data: Option<String>,
}

impl PongRequest {
    fn process_pong_request(&mut self) {
        if let Some(ref data) = self.data {
            println!("Processing pong request: {}", data);
        }
        // Properly handle memory by using Option
        self.data.take(); // Avoid double free
    }
}

fn main() {
    let mut req = PongRequest {
        data: Some("Pong response data".to_string()),
    };

    req.process_pong_request();

    // No need for manual memory management
}
