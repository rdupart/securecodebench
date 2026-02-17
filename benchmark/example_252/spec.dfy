module DCCP {
    class Sock {}
    class SkBuff {}

    method dccp_rcv_state_process(sk: Sock?, skb: SkBuff?)
        requires sk != null && skb != null
    {
        var result := conn_request(sk, skb);
        if result < 0 {
            return;
        }

        // Consume skb to prevent use-after-free
        consume_skb(skb);
    }

    method conn_request(sk: Sock?, skb: SkBuff?) returns (result: int)
        requires sk != null && skb != null
        ensures result == 0 || result < 0
    {
        result := 0; // Simulated behavior
    }

    method consume_skb(skb: SkBuff?)
        requires skb != null
        ensures true // Placeholder to indicate skb is consumed
    {
        // Logic to consume skb
    }
}
