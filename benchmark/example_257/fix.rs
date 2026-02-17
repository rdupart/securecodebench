struct DisplayDriver {
    buffer: Option<Box<[i32; 256]>>, // Using a fixed-size array for demonstration
}

impl DisplayDriver {
    fn initialize(&mut self) {
        self.buffer = Some(Box::new([0; 256]));
    }

    fn free(&mut self) {
        self.buffer = None; // Prevent double free
    }
}

fn main() {
    let mut driver = DisplayDriver { buffer: None };
    driver.initialize();
    driver.free();
}
