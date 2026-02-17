struct MyStruct {
    data: Option<Box<i32>>,
}

fn process_data(s: &Option<Box<i32>>) {
    match s {
        Some(data) => {
            println!("Processing data: {}", **data);
        }
        None => {
            eprintln!("Error: NULL pointer dereference attempt.");
        }
    }
}

fn main() {
    let s: Option<Box<i32>> = None; // Simulating a NULL pointer
    process_data(&s); // Now safely handled
}
