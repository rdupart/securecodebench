fn form_set_pptp_user_list(user_list: &str) {
    const MAX_USERS: usize = 10;
    const USERNAME_LENGTH: usize = 32;

    let mut users: Vec<String> = Vec::with_capacity(MAX_USERS);
    
    // Safe handling of user_list
    for _ in 0..MAX_USERS {
        let user = &user_list[..user_list.len().min(USERNAME_LENGTH)];
        users.push(user.to_string());
    }
    println!("User list set successfully.");
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        println!("Usage: {} <user_list>", args[0]);
        return;
    }
    form_set_pptp_user_list(&args[1]);
}
