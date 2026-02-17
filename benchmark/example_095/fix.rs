struct CDwnBindInfo {
    data: i32,
}

fn safe_function() {
    let info = Box::new(CDwnBindInfo { data: 42 });
    
    // Properly use the allocated memory before it goes out of scope
    println!("Data: {}", info.data);
    // No need to manually free; Rust handles it automatically
}

fn main() {
    safe_function();
}
