struct SkBuff {
    data_len: usize,
    frag_list: Option<Box<SkBuff>>,
}

struct Sock {
    // Placeholder for socket structure
}

fn sctp_sock_rfree_frag(skb: &mut SkBuff) {
    if skb.data_len == 0 {
        return;
    }

    let mut frag = skb.frag_list.take();
    while let Some(frag_box) = frag {
        sctp_sock_rfree_frag(&mut frag_box);
        frag = frag_box.frag_list;
    }
}

fn sctp_skb_set_owner_r_frag(skb: &mut SkBuff, sk: &Sock) {
    if skb.data_len == 0 {
        return;
    }

    let mut frag = skb.frag_list.take();
    while let Some(frag_box) = frag {
        sctp_skb_set_owner_r_frag(&mut frag_box, sk);
        frag = frag_box.frag_list;
    }
}
