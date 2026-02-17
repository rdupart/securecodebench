struct SCSIClient {
    id: i32,
    user_client: Option<Box<i32>>,
}

fn process_client(client: &mut SCSIClient) {
    if client.user_client.is_none() {
        println!("Error: userClient is None for client ID: {}", client.id);
        return; // Properly handle the None case
    }
    // Safe operation
    if let Some(ref mut user_client) = client.user_client {
        *user_client = Box::new(42);
    }
}

fn main() {
    let mut client = SCSIClient {
        id: 1,
        user_client: None, // Simulating the vulnerability
    };
    process_client(&mut client);
}
