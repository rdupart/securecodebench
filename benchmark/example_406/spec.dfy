module SCTP_Socket {

  datatype SkBuff = SkBuff(data_len: int, frags: seq<int>)

  predicate AllNonNeg(s: SkBuff)
  {
    s.data_len >= 0 && (forall i :: 0 <= i < |s.frags| ==> s.frags[i] >= 0)
  }

  method sctp_sock_rfree_frag(skb: SkBuff)
    requires AllNonNeg(skb)
    ensures AllNonNeg(skb)
  {
  }

  method sctp_skb_set_owner_r_frag(skb: SkBuff, sk: int)
    requires AllNonNeg(skb)
    ensures AllNonNeg(skb)
  {
  }
}
