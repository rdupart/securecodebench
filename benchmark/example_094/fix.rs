struct Document {
    data: Option<String>,
}

impl Document {
    fn process(&mut self) {
        if let Some(ref data) = self.data {
            println!("Processing document: {}", data);
            self.data = None; // Prevent use-after-free
        }
    }
}

fn create_document() {
    let mut doc = Document {
        data: Some("This is a test document.".to_string()),
    };
    doc.process();
    // doc.data is now None after processing
    match doc.data {
        Some(ref data) => println!("Document data after processing: {}", data),
        None => println!("Document data has been freed."),
    }
}

fn main() {
    create_document();
}
