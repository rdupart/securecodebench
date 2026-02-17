fn process_request(param: Option<&str>) {
    let query: String;

    // Properly handle None values in parameters
    match param {
        Some(p) if p == "[nil]" => {
            // Prevents bypassing intended restrictions
            query = "SELECT * FROM users WHERE id IS NULL".to_string();
        },
        Some(p) => {
            query = format!("SELECT * FROM users WHERE id = '{}'", p);
        },
        None => {
            query = "SELECT * FROM users WHERE id IS NULL".to_string();
        }
    }

    // Simulate executing the query
    println!("Executing query: {}", query);
}

fn main() {
    let param = Some("[nil]"); // Example input
    process_request(param);
}
