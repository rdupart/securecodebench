struct Resource {
    data: Option<Vec<u8>>,
}

impl Resource {
    fn process(&mut self) {
        if let Some(data) = self.data.take() { // Take the data to avoid double free
            // Some processing on data
        }
    }
}

fn main() {
    let mut res = Resource { data: Some(vec![0; 100]) };
    res.process();
    // No need to free explicitly, Rust handles memory safety
}
