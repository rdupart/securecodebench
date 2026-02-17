struct Object {
    data: Option<String>,
}

fn action_call_method(obj: &mut Object) {
    if let Some(ref data) = obj.data {
        println!("Data: {}", data);
        obj.data = None; // Prevent use-after-free
    }
}

fn exploit() {
    let mut obj = Object {
        data: Some("Hello, World!".to_string()),
    };
    
    action_call_method(&mut obj);
    
    // Safe to check if obj.data is None
    if obj.data.is_none() {
        println!("Data has been freed.");
    }
}

fn main() {
    exploit();
}
