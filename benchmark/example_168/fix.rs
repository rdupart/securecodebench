fn get_preferred_tag(gf_tag: &str) -> Option<&'static str> {
    const LOC_GRANDFATHERED: [&str; 9] = [
        "art-lojban", "i-klingon", "i-lux", "i-navajo", "no-bok", "no-nyn",
        "cel-gaulish", "en-GB-oed", "i-ami",
    ];
    
    // Logic to find the preferred tag
    for (i, tag) in LOC_GRANDFATHERED.iter().enumerate() {
        if *tag == gf_tag {
            return Some(tag);
        }
    }
    None
}

fn main() {
    let tag = "art-lojban";
    if let Some(preferred) = get_preferred_tag(tag) {
        println!("Preferred tag: {}", preferred);
    } else {
        println!("No preferred tag found.");
    }
}
