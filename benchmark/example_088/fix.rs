struct FlashObject {
    data: Option<String>,
}

impl FlashObject {
    fn unload(&mut self) {
        self.data = None; // Safely unload
    }

    fn access(&self) {
        if let Some(ref data) = self.data {
            println!("Accessing flash data: {}", data);
        }
    }
}

fn main() {
    let mut flash = FlashObject {
        data: Some("Flash content".to_string()),
    };

    flash.access();
    flash.unload(); // Properly unload

    // Prevent access after free
    flash.access(); // Safe access check
}
