use std::env;

fn fixed_function(template: &str) {
    let buffer = format!("{}", template); // Safe formatting
    println!("{}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <template>", args[0]);
        std::process::exit(1);
    }
    fixed_function(&args[1]);
}
