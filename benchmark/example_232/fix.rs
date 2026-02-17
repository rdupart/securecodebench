struct ImageBuffer {
    mode: usize,
    buffer: [i32; 10],
}

impl ImageBuffer {
    fn process_image(&mut self) {
        if self.mode >= 10 {
            println!("Invalid mode: {}", self.mode);
            return; // Prevent out-of-bounds access
        }
        println!("Processing image with mode: {}", self.mode);
        self.buffer[self.mode] = 1; // Safe access
    }
}

fn main() {
    let mut img_buf = ImageBuffer {
        mode: 15, // Invalid mode
        buffer: [0; 10],
    };
    img_buf.process_image();
}
