#[derive(Debug)]
struct CJSON {
    string: String,
    is_deleted: bool,
}

impl CJSON {
    fn new(string: &str) -> Self {
        CJSON {
            string: string.to_string(),
            is_deleted: false,
        }
    }

    fn delete(&mut self) {
        if self.is_deleted {
            return;
        }
        self.is_deleted = true;
    }

    fn print(&mut self) {
        if self.is_deleted {
            return;
        }
        println!("{}", self.string);
        self.delete();
    }
}

fn main() {
    let mut item = CJSON::new("Hello, World!");
    item.print();
    // item.print(); // This is now safe and will not cause double free
}
