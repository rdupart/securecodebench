struct PrintJob {
    job_id: i32,
    // Other job-related fields
}

struct PrintQueue {
    jobs: Vec<PrintJob>,
}

fn cupsd_do_select(queue: &mut PrintQueue) {
    for i in 0..queue.jobs.len() {
        // Simulate client disconnection
        if i == 5 {
            // Instead of dropping jobs, we just adjust the length
            queue.jobs.truncate(i); // Properly maintain reference count
            return;
        }
        println!("Processing job {}", queue.jobs[i].job_id);
    }
}

fn main() {
    let mut queue = PrintQueue {
        jobs: (1..=10).map(|id| PrintJob { job_id: id }).collect(),
    };
    cupsd_do_select(&mut queue);
}
