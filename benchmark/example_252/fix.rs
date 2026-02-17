use std::ptr;

struct Sock;
struct SkBuff {
    data: *mut u8,
}

struct DccpHdr {
    dccph_type: u8,
}

fn dccp_rcv_state_process(sk: &Sock, skb: &mut SkBuff) {
    let dh: &DccpHdr = unsafe { &*(skb.data as *mut DccpHdr) };

    if conn_request(sk, skb) < 0 {
        return;
    }

    // Fixed code: skb is now consumed properly
    consume_skb(skb);
}

fn conn_request(sk: &Sock, skb: &SkBuff) -> i32 {
    // Simulated connection request logic
    0
}

fn consume_skb(skb: &mut SkBuff) {
    // Logic to consume the skb
    unsafe { ptr::drop_in_place(skb); }
}
