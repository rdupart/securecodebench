struct GPUResource {
    data: Option<Box<i32>>,
}

impl GPUResource {
    fn new() -> Self {
        GPUResource { data: Some(Box::new(42)) }
    }

    fn free_resource(&mut self) {
        self.data.take(); // Safely free the resource
    }

    fn process_resource(&self) {
        if let Some(ref data) = self.data {
            println!("Processing data: {}", data);
        }
    }
}

fn safe_example() {
    let mut resource = GPUResource::new();
    resource.process_resource();
    resource.free_resource(); // Safe free
    // No double free occurs here
}

fn main() {
    safe_example();
}
