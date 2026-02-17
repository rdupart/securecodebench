use std::io;

fn form_set_ad_push_info(mac: &str) {
    const MAX_MAC_LENGTH: usize = 18; // Maximum length for MAC address (xx:xx:xx:xx:xx:xx)
    
    if mac.len() >= MAX_MAC_LENGTH {
        eprintln!("Error: MAC address too long");
        return;
    }
    
    let buffer: String = mac.to_string();
    println!("MAC Address set to: {}", buffer);
}

fn main() {
    let mut input = String::new();
    println!("Enter MAC address:");
    io::stdin().read_line(&mut input).expect("Failed to read line");
    let mac = input.trim();
    form_set_ad_push_info(mac);
}
