struct Document {
    width: u32,
    height: u32,
    canvas: Option<Box<()>>, // Using Option to manage memory safely
}

impl Document {
    fn process_document(&mut self) {
        self.canvas = Some(Box::new(())); // Allocate memory for SkCanvas

        // Memory is automatically freed when going out of scope
        self.canvas = None; // Prevent double free
    }
}

fn main() {
    let mut doc = Document { width: 800, height: 600, canvas: None };
    doc.process_document();
}
