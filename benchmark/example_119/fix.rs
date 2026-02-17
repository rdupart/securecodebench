struct Object {
    data: i32,
}

fn fixed_example() {
    let mut obj: Option<Box<Object>> = Some(Box::new(Object { data: 42 }));

    // Free the object
    obj = None; // Automatically dropped, preventing use-after-free

    // Safe check before use
    if let Some(o) = obj {
        println!("Data: {}", o.data);
    } else {
        println!("Object has been freed.");
    }
}

fn main() {
    fixed_example();
}
