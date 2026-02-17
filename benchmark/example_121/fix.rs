struct Object {
    id: i32,
    data: Option<String>,
}

fn safe_example(obj: &mut Object) {
    obj.data = None; // Prevent use-after-free by nullifying the pointer
}

fn main() {
    let mut obj = Object {
        id: 1,
        data: Some(String::from("Hello, World!")),
    };

    safe_example(&mut obj);
    
    // Check if data is None before accessing
    match &obj.data {
        Some(data) => println!("Data: {}", data),
        None => println!("Data has been freed."),
    }
}
