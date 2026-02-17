use std::fmt;

fn udisks_log(format: &str, args: fmt::Arguments) {
    // Fixed: Use a safe format string
    println!("Filesystem label: {}", format);
    println!("{}", args);
}

fn main() {
    // Simulating a safe filesystem label
    let label = "my_filesystem_label";
    udisks_log("Filesystem label: {}", format_args!("{}", label));
}
