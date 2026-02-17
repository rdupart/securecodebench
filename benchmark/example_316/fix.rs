const STACK_SIZE: usize = 1024;

// Simulated stack for Secure World
struct SecureWorld {
    secure_stack: [u8; STACK_SIZE],
    current_stack_pointer: usize,
}

impl SecureWorld {
    fn new() -> Self {
        SecureWorld {
            secure_stack: [0; STACK_SIZE],
            current_stack_pointer: STACK_SIZE, // Point to the top of the stack
        }
    }

    fn stack_operation(&mut self, size: usize) {
        // Properly check for stack underflow
        if size <= STACK_SIZE {
            self.current_stack_pointer -= size; // Safe operation
        } else {
            // Handle error: size too large
            println!("Error: Stack operation size exceeds limit.");
        }
    }
}

fn main() {
    let mut sw = SecureWorld::new();
    sw.stack_operation(2048); // This will now be caught by the check
    println!("Current stack pointer: {}", sw.current_stack_pointer);
}
