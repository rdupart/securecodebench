#[derive(Debug)]
struct Node {
    next: Option<Box<Node>>,
    ref_count: usize,
}

impl Node {
    fn new() -> Self {
        Node { next: None, ref_count: 1 }
    }

    fn delete_node(&mut self) {
        if self.ref_count > 0 {
            self.ref_count -= 1;
        }
    }
}

fn clone_attribute(node: &mut Option<Box<Node>>) {
    if let Some(ref mut n) = node {
        let mut new_node = Box::new(Node::new());
        new_node.next = n.next.take();

        // Increase reference count before deletion
        n.ref_count += 1;

        // Safe to delete the original node
        n.delete_node(); // No use-after-free here
    }
}

fn main() {
    let mut node = Some(Box::new(Node::new()));
    clone_attribute(&mut node);
}
