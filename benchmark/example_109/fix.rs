struct MPEG4Data {
    data: Option<String>,
}

impl MPEG4Data {
    fn process(&mut self) {
        if let Some(ref data) = self.data {
            println!("Processing data: {}", data);
            self.data = None; // Prevent use-after-free
        }
    }
}

fn main() {
    let mut m_data = MPEG4Data {
        data: Some(String::from("Sample MPEG-4 data")),
    };

    // Simulate processing
    m_data.process();

    // Safe access after free
    match m_data.data {
        Some(ref data) => println!("Data after free: {}", data),
        None => println!("Data has been freed."),
    }
}
