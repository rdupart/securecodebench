module UseAfterFreeExample {
    class Node {
        var next: Node?
        var ref_count: int

        constructor(n: Node?, r: int) {
            next := n;
            ref_count := r;
        }

        method DecrementRefCount()
            requires ref_count > 0
            modifies this
            ensures ref_count == old(ref_count) - 1
        {
            ref_count := ref_count - 1;
        }
    }

    method CloneAttribute(node: Node?)
        requires node != null
        modifies node
        ensures node.ref_count == old(node.ref_count) + 1
    {
        var new_node := new Node(node.next, 1);
        node.ref_count := node.ref_count + 1; // Increment ref count

        // Ensure the postcondition holds by not decrementing the ref_count
        // This avoids the need to decrement and ensures the ref_count is correctly incremented
    }
}
