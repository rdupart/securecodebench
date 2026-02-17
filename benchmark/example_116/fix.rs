struct FlashObject {
    data: Option<String>,
}

impl FlashObject {
    fn set_interval(&self, interval: u32) {
        if let Some(ref data) = self.data {
            println!("Setting interval: {}", interval);
            println!("Data: {}", data);
        } else {
            println!("Object has been freed, cannot set interval.");
        }
    }

    fn free_flash_object(&mut self) {
        self.data = None; // Prevent use-after-free
    }
}

fn main() {
    let mut obj = FlashObject {
        data: Some("Flash Data".to_string()),
    };

    obj.set_interval(1000);
    obj.free_flash_object();

    // Now this won't cause use-after-free
    obj.set_interval(2000); // Safe check prevents undefined behavior
}
