struct Resource {
    data: Option<Box<i32>>,
}

fn safe_example() {
    let mut res = Resource { data: Some(Box::new(42)) };

    // Free the resource
    res.data = None; // Prevent use after free

    // Safe check before accessing
    if let Some(value) = res.data {
        println!("Value: {}", value);
    } else {
        println!("Data has been freed.");
    }
}

fn main() {
    safe_example();
}
