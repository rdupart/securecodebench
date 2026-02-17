const MAX_KEYS: usize = 10;

const KEY_TYPES: [&str; MAX_KEYS] = [
    "int",
    "string",
    "float",
    "bool",
    "list",
    "map",
    "set",
    "tuple",
    "none",
    "object",
];

fn xrow_header_decode(key_index: isize) {
    if key_index < 0 || key_index >= MAX_KEYS as isize {
        eprintln!("Error: Invalid key index {}", key_index);
        return;
    }
    println!("Key type: {}", KEY_TYPES[key_index as usize]);
}

fn main() {
    xrow_header_decode(12); // This will now print an error message
}
