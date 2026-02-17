struct TCPListener {
    port: u16,
    address: String,
}

fn cleanup_listener(listener: TCPListener) {
    // Rust automatically handles memory cleanup
}

fn start_server(enable_auth: bool) {
    let listener = TCPListener {
        port: 22,
        address: "0.0.0.0".to_string(),
    };

    if enable_auth {
        // Simulate some post-authentication logic
        println!("Listening on {}:{}", listener.address, listener.port); // Safe use
        cleanup_listener(listener);
    } else {
        cleanup_listener(listener);
    }
}

fn main() {
    start_server(true);
}
