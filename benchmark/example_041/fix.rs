use std::io::{self, Write};

fn form_set_vlan_policy(qvlan_truck_port: &str) {
    const BUFFER_SIZE: usize = 32;
    if qvlan_truck_port.len() >= BUFFER_SIZE {
        eprintln!("Input too long!");
        return;
    }
    let mut buffer = [0u8; BUFFER_SIZE];
    buffer[..qvlan_truck_port.len()].copy_from_slice(qvlan_truck_port.as_bytes());
    println!("VLAN Policy set: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        println!("Usage: {} <qvlan_truck_port>", args[0]);
        return;
    }
    form_set_vlan_policy(&args[1]);
}
