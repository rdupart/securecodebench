fn kbasep_vinstr_attach_client(client_count: usize) {
    // Check for potential overflow before multiplication
    if client_count > usize::MAX / std::mem::size_of::<i32>() {
        eprintln!("Integer overflow detected");
        return;
    }

    let size = client_count * std::mem::size_of::<i32>();
    let clients: Vec<i32> = Vec::with_capacity(size / std::mem::size_of::<i32>());
    
    // Simulate some operations
    for i in 0..client_count {
        clients.push(i as i32);
    }

    // Memory is automatically freed when `clients` goes out of scope
}

fn main() {
    kbasep_vinstr_attach_client(1_000_000_000); // Example call with a large number
}
