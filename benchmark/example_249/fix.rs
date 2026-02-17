struct CacheEntry {
    offset: i32,
    data: Option<String>,
}

fn process_cache_entry(entry: &mut CacheEntry) {
    if entry.offset < 0 || entry.offset >= 100 {
        println!("Invalid offset");
        return;
    }
    // Safely handle the data before dropping it
    if let Some(ref data) = entry.data {
        println!("Data: {}", data);
    }
    entry.data = None; // Prevent use-after-free
}

fn main() {
    let mut entry = CacheEntry {
        offset: 10,
        data: Some("This is a cache entry".to_string()),
    };
    
    process_cache_entry(&mut entry);
}
