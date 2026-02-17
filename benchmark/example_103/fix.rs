struct Object {
    value: i32,
}

fn safe_example(obj: Option<Box<Object>>) {
    if let Some(mut obj) = obj {
        println!("Value: {}", obj.value);
        // obj will be dropped here, preventing use-after-free
    }
}

fn instance_of_example() {
    let obj = Some(Box::new(Object { value: 42 }));
    safe_example(obj);
    // obj is now dropped, and we cannot access it
}

fn main() {
    instance_of_example();
}
