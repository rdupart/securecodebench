struct SLPDKnownDA {
    data: Option<String>,
}

impl SLPDKnownDA {
    fn add(&mut self, new_data: &str) {
        self.data = Some(new_data.to_string()); // Safe memory management
    }
}

fn main() {
    let mut da = SLPDKnownDA { data: None };
    da.add("example data");
}
