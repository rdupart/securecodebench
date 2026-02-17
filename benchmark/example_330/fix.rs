struct IOAccelerator {
    data: Option<i32>,
}

fn process_accelerator(accel: &IOAccelerator) {
    match accel.data {
        Some(value) => println!("Data: {}", value),
        None => println!("Data is None, cannot dereference."),
    }
}

fn main() {
    let accel = IOAccelerator { data: None }; // Vulnerable state
    process_accelerator(&accel);
}
