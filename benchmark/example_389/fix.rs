struct Account {
    balance: u128,
    allowance: u128,
}

fn transfer_from(from: &mut Account, to: &mut Account, value: u128) -> bool {
    // Correct logic: check if value exceeds allowance
    if value > from.allowance {
        return false; // Reject transfer if value exceeds allowance
    }
    from.balance -= value;
    to.balance += value;
    true // Transfer is successful
}

fn main() {
    let mut alice = Account { balance: 1000, allowance: 500 };
    let mut bob = Account { balance: 500, allowance: 0 };

    // This should succeed now
    if transfer_from(&mut alice, &mut bob, 300) {
        println!("Transfer successful!");
    } else {
        println!("Transfer failed!");
    }
}
