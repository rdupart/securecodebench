struct Timer {
    callback: fn(),
}

struct Document {
    geolocation_timer: Option<Box<Timer>>,
}

impl Document {
    fn delete(&mut self) {
        self.geolocation_timer.take(); // Properly drop the timer
    }

    fn trigger_geolocation(&self) {
        if let Some(timer) = &self.geolocation_timer {
            (timer.callback)(); // Safe to call if Some
        }
    }
}

fn geolocation_callback() {
    println!("Geolocation callback executed.");
}

fn main() {
    let mut doc = Document {
        geolocation_timer: Some(Box::new(Timer {
            callback: geolocation_callback,
        })),
    };

    doc.delete(); // Document is deleted, timer is dropped
    doc.trigger_geolocation(); // Safe, will not execute callback
}
