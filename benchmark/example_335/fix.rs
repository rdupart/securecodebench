struct GPSInfo {
    gps_altitude: f64,
}

fn process_gps_info(info: &GPSInfo, tag: &str) {
    if tag == "TAG_GPS_ALT" {
        // Safe formatting in Rust
        println!("GPS Altitude: {:.6}", info.gps_altitude);
    }
}

fn main() {
    let info = GPSInfo { gps_altitude: 123.456 };
    process_gps_info(&info, "TAG_GPS_ALT");
}
