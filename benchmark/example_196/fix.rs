struct PathRecord {
    next: Option<Box<PathRecord>>,
    data: i32,
}

fn ppr_flatten_rec(head: &mut PathRecord) {
    let mut current: Option<&mut PathRecord> = Some(head);
    while let Some(node) = current {
        if node.data > 100 {
            node.next = None; // Properly initialize next pointer
        } else {
            let new_node = Box::new(PathRecord { next: None, data: node.data + 1 });
            node.next = Some(new_node);
        }
        current = node.next.as_deref_mut();
    }
}

fn main() {
    let mut head = PathRecord { next: None, data: 0 };
    ppr_flatten_rec(&mut head);
}
