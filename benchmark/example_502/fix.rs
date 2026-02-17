use std::sync::{Mutex, Arc};

struct BusContext {
    lock: Mutex<()>,
    data: Option<Box<i32>>,
}

impl BusContext {
    fn msm_bus_floor_vote_context(&mut self) {
        let _guard = self.lock.lock().unwrap();

        if let Some(data) = self.data.take() {
            drop(_guard); // Release lock before freeing
            // Freeing the data outside of the lock
            drop(data);
            return; // Exit after freeing
        }

        // Reacquire lock to safely allocate new data
        let _guard = self.lock.lock().unwrap();
        self.data = Some(Box::new(0)); // Allocate new data
    }
}
