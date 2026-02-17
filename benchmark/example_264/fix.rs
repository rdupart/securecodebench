use std::sync::{Arc, Mutex};
use std::collections::LinkedList;

struct PktNode {
    data: i32,
}

struct PktList {
    list: Mutex<LinkedList<Arc<PktNode>>>,
}

impl PktList {
    fn new() -> Self {
        PktList {
            list: Mutex::new(LinkedList::new()),
        }
    }

    fn add_pkt(&self, data: i32) {
        let new_pkt = Arc::new(PktNode { data });
        let mut list = self.list.lock().unwrap();
        list.push_back(new_pkt);
    }

    fn remove_pkt(&self, pkt: Arc<PktNode>) {
        let mut list = self.list.lock().unwrap();
        list.retain(|node| !Arc::ptr_eq(node, &pkt));
    }

    fn concurrent_operations(&self) {
        self.add_pkt(1);
        self.add_pkt(2);
        
        let list = self.list.lock().unwrap();
        let pkt1 = list.front().unwrap().clone();
        let pkt2 = list.iter().nth(1).unwrap().clone();
        
        drop(list); // Release lock before removing
        self.remove_pkt(pkt1);
        self.remove_pkt(pkt2);
    }
}

fn main() {
    let pkt_list = Arc::new(PktList::new());
    pkt_list.concurrent_operations();
}
