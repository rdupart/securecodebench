struct Resource {
    data: Option<Vec<i32>>,
}

impl Resource {
    fn process_resource(&mut self) {
        self.data = Some(vec![0; 10]); // Allocate memory

        // Simulate some processing
        if let Some(ref mut data) = self.data {
            for i in 0..10 {
                data[i] = i as i32;
            }
        }

        // Memory is automatically freed when going out of scope
        self.data = None; // Avoid double free
    }
}

fn main() {
    let mut res = Resource { data: None };
    res.process_resource();
}
