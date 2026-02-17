struct WebSocketChannel {
    buffer: Vec<u8>,
}

impl WebSocketChannel {
    fn new() -> Self {
        WebSocketChannel {
            buffer: vec![0; 1024],
        }
    }

    fn resize_buffer(&mut self, new_size: usize) {
        if new_size > self.buffer.len() {
            // Check for potential overflow
            if new_size > usize::MAX - self.buffer.len() {
                panic!("Error: Buffer size overflow");
            }
            self.buffer.resize(self.buffer.len() + new_size, 0);
        }
    }

    fn receive_data(&mut self, data_size: usize) {
        self.resize_buffer(data_size);
        // Simulate receiving data
        self.buffer[0..data_size].fill(0);
    }
}

fn main() {
    let mut channel = WebSocketChannel::new();
    
    // Simulate receiving a large amount of data
    channel.receive_data(100); // Safe size
}
