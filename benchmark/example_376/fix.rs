struct Map {
    data: String,
}

fn send_map(map: &Map) {
    // Simulate sending map data over the network
    println!("Sending map data: {}", map.data);
}

fn disconnect(map: &mut Option<Map>) {
    *map = None; // Prevent dangling pointer
}

fn process_map() {
    let mut map = Some(Map {
        data: String::from("Map Data"),
    });

    if let Some(ref m) = map {
        send_map(m);
    }

    disconnect(&mut map);

    // Safe access check
    if let Some(ref m) = map {
        println!("Map data after disconnect: {}", m.data); // This won't execute
    } else {
        println!("Map has been disconnected.");
    }
}

fn main() {
    process_map();
}
