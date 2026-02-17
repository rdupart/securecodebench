struct AudioDevice {
    buffer: Option<Box<[u8; 1024]>>, // Use Option to manage memory safely
}

fn open_audio_device() -> AudioDevice {
    let device = AudioDevice {
        buffer: Some(Box::new([0; 1024])), // Allocate buffer
    };
    // Simulate some operations
    // No double free, automatically managed by Rust's ownership model
    device
}

fn main() {
    let device = open_audio_device();
    // No need to manually free, Rust handles it
}
