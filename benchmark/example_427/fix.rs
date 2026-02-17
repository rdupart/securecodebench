use std::env;

fn process_template(template: &str) {
    // Fixed code: using a safe format string
    println!("{}", template);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <template>", args[0]);
        std::process::exit(1);
    }
    process_template(&args[1]);
}
