struct URLRequest {
    url: String,
}

impl URLRequest {
    fn load_url(&self) {
        // Simulating loading a URL
        println!("Loading URL: {}", self.url);
    }
}

fn process_request() {
    let request = URLRequest {
        url: String::from("http://example.com"),
    };

    // Use the request before it goes out of scope
    request.load_url();
    // No need to manually free memory; Rust handles it automatically
}

fn main() {
    process_request();
}
