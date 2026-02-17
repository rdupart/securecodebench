struct ArrayObject {
    data: Option<Vec<i32>>,
}

impl ArrayObject {
    fn unserialize(&mut self, serialized: &str) {
        if serialized == "valid" {
            self.data = Some(vec![0; 10]);
        } else {
            self.data = None; // Prevent use-after-free
        }
    }

    fn use_array(&self) {
        match &self.data {
            Some(data) => {
                for &value in data {
                    println!("{}", value);
                }
            }
            None => {
                println!("Array is empty or not initialized.");
            }
        }
    }
}

fn main() {
    let mut obj = ArrayObject { data: None };
    obj.unserialize("invalid");
    obj.use_array(); // Safe usage
}
