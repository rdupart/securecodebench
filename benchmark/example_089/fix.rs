struct Node {
    data: String,
    next: Option<Box<Node>>,
}

fn free_node(node: Box<Node>) {
    // Automatically freed when going out of scope
}

fn process_nodes(head: Option<Box<Node>>) {
    let mut current = head;
    while let Some(node) = current {
        println!("{}", node.data);
        current = node.next; // Move to next node
        // Node will be freed when going out of scope
    }
}

fn main() {
    let head = Some(Box::new(Node {
        data: String::from("Hello"),
        next: Some(Box::new(Node {
            data: String::from("World"),
            next: None,
        })),
    }));

    process_nodes(head); // Safe function call
}
