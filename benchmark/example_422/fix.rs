struct SystemUIActivity {
    id: i32,
    name: String,
}

fn start_activity(activity: Option<&SystemUIActivity>) {
    match activity {
        Some(act) => println!("Starting activity: {}", act.name),
        None => println!("Activity is None, cannot start."),
    }
}

fn trigger_crash() {
    let activity: Option<SystemUIActivity> = None; // Simulating external access
    // Properly handle the case where activity might be None
    if activity.is_none() {
        println!("Error: Attempted to start a None activity.");
        return;
    }
    start_activity(activity.as_ref());
}

fn main() {
    trigger_crash();
}
