struct HIDDevice {
    data: Option<Box<i32>>, // Using Option to handle nullable data
}

fn process_device(device: &Option<HIDDevice>) {
    match device {
        Some(dev) => {
            if let Some(value) = &dev.data {
                println!("Device data: {}", value);
            } else {
                eprintln!("Error: Device data is NULL");
            }
        }
        None => {
            eprintln!("Error: Invalid device");
        }
    }
}

fn main() {
    let device: Option<HIDDevice> = None; // Simulating a NULL pointer
    process_device(&device); // Safely handled
}
