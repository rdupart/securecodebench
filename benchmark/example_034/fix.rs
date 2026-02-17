fn set_ip_bind(ip: &str) {
    let buffer = format!("Binding IP: {}", ip);
    println!("{}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        // Limit input length to prevent overflow
        let ip = &args[1];
        if ip.len() <= 15 { // Assuming IPv4 format
            set_ip_bind(ip);
        } else {
            eprintln!("IP address too long");
        }
    }
}
