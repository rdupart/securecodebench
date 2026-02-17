struct DnsQuery {
    name: Option<String>,
    query_type: i32,
}

fn process_dns_response(query: &DnsQuery, response: &str) {
    if query.name.is_none() {
        println!("Query name is None, aborting processing.");
        return;
    }

    if response == "valid_response" {
        if let Some(name) = &query.name {
            println!("Processing valid response for {}", name);
        }
    } else {
        println!("Invalid response, cannot dereference query.name.");
    }
}

fn main() {
    let query = DnsQuery { name: None, query_type: 0 }; // Initialize with None
    process_dns_response(&query, "invalid_response");
}
