struct CDisplayPointer {
    data: Option<String>,
}

impl CDisplayPointer {
    fn on_property_change(&mut self) {
        if let Some(ref data) = self.data {
            println!("Data: {}", data);
            self.data = None; // Prevent use-after-free
        }
    }

    fn trigger_event(&mut self) {
        self.on_property_change();
        match &self.data {
            Some(data) => println!("Accessing data: {}", data),
            None => println!("Data has been freed."),
        }
    }
}

fn main() {
    let mut ptr = CDisplayPointer {
        data: Some("Hello, World!".to_string()),
    };
    ptr.trigger_event();
}
