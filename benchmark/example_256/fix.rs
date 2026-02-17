struct Resource {
    data: i32,
}

fn fixed_double_free_example() {
    let mut res: Option<Box<Resource>> = Some(Box::new(Resource { data: 42 }));

    // Free the resource
    res = None; // Prevent double free by dropping the resource
}

fn main() {
    fixed_double_free_example();
}
