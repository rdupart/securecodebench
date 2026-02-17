struct Device {
    id: i32,
    data: Option<i32>, // Use Option to handle potential null
}

fn handle_remote_desktop(device: &Device) {
    println!("Handling remote desktop for device ID: {}", device.id);

    // Check if data is None before dereferencing
    match device.data {
        Some(value) => println!("Value: {}", value),
        None => println!("Error: data is None for device ID: {}", device.id),
    }
}

fn main() {
    let device = Device {
        id: 1,
        data: None, // This will now be handled safely
    };

    handle_remote_desktop(&device);
}
