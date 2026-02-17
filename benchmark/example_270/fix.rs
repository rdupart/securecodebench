struct Resource {
    data: i32,
}

fn process_resource(res: &mut Option<Box<Resource>>) {
    if let Some(resource) = res.take() {  // Take ownership and set to None
        println!("Processing resource with data: {}", resource.data);
    }
}

fn fixed_example() {
    let mut res = Some(Box::new(Resource { data: 42 }));

    process_resource(&mut res);  // First call to process_resource
    process_resource(&mut res);  // Second call to process_resource (safe)
}

fn main() {
    fixed_example();
}
