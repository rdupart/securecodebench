struct PlistNode {
    node_type: i32,
    next: Option<Box<PlistNode>>,
    key: Option<String>,
}

impl PlistNode {
    fn free_data(self) {
        if self.node_type == 1 { // Assuming type 1 is PLIST_KEY
            // key is dropped automatically when PlistNode is dropped
        }
    }
}

fn main() {
    let node = PlistNode {
        node_type: 1,
        next: None,
        key: Some(String::from("testkey")),
    };

    // Safe usage, Rust handles memory automatically
    node.free_data(); // Safe call
}
