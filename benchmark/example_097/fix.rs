struct Object {
    value: i32,
}

fn safe_example() {
    let obj = Box::new(Object { value: 42 });

    // Use the object safely before it goes out of scope
    println!("Value: {}", obj.value);

    // The Box will be automatically freed when it goes out of scope
}

fn main() {
    safe_example();
}
