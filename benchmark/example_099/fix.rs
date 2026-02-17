struct CMarkup {
    data: String,
}

fn on_property_change(markup: &CMarkup) {
    println!("Property changed: {}", markup.data);
}

fn process_markup() {
    let markup = CMarkup {
        data: String::from("Initial data"),
    };

    // Simulating a property change event
    on_property_change(&markup);

    // No need to free memory explicitly in Rust
}

fn main() {
    process_markup();
}
