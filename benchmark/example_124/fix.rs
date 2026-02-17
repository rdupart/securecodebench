struct LoadVars {
    data: Option<String>,
}

impl LoadVars {
    fn decode(&mut self) {
        // Simulate loading data
        self.data = Some("Sensitive Data".to_string());

        // Properly handle the data
        if let Some(ref data) = self.data {
            println!("Data: {}", data);
        }

        // Data is automatically dropped when it goes out of scope
        self.data = None; // Explicitly clear the reference
    }
}

fn main() {
    let mut lv = LoadVars { data: None };
    lv.decode();
}
