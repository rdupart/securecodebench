struct IOAccelSharedUserClient2 {
    resource_id: i32,
    resource_data: Option<*mut std::ffi::c_void>,
}

fn page_off_resource(client: &IOAccelSharedUserClient2) {
    // Check for None (NULL) before dereferencing
    if client.resource_data.is_none() {
        println!("Invalid client or resource data is NULL.");
        return;
    }

    // Process resource data
    println!("Processing resource data...");
}

fn main() {
    let client = IOAccelSharedUserClient2 {
        resource_id: 1,
        resource_data: None, // Simulating the vulnerability
    };

    page_off_resource(&client);
}
