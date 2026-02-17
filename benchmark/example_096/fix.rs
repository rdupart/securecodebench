struct Object {
    value: i32,
}

fn fixed_example() {
    let obj = Box::new(Object { value: 42 });

    // Properly handle the object before dropping
    println!("Value: {}", obj.value);

    // The Box will be dropped automatically when it goes out of scope
}

fn main() {
    fixed_example();
}
