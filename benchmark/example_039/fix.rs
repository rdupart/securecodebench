use std::fmt;

fn form_set_remote_dhcp_for_ap(startip: &str, endip: &str, leasetime: &str, gateway: &str, dns1: &str, dns2: &str) {
    let buffer = format!(
        "Setting DHCP: Start IP: {}, End IP: {}, Lease Time: {}, Gateway: {}, DNS1: {}, DNS2: {}",
        startip, endip, leasetime, gateway, dns1, dns2
    );

    if buffer.len() > 256 {
        eprintln!("Input data is too long.");
        return;
    }

    println!("{}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 7 {
        eprintln!("Usage: {} <startip> <endip> <leasetime> <gateway> <dns1> <dns2>", args[0]);
        return;
    }
    form_set_remote_dhcp_for_ap(&args[1], &args[2], &args[3], &args[4], &args[5], &args[6]);
}
