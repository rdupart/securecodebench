module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method sub_42261C(ip6addr: seq<char>) 
        requires |ip6addr| <= 15
        ensures SafeCopy(|ip6addr|, 16)
    {
        var buffer := new char[16];
        var len := |ip6addr|;

        // Copy the input to the buffer safely
        var copied := 0;
        while copied < len
            invariant 0 <= copied <= len
            invariant SafeCopy(copied, 16)
        {
            buffer[copied] := ip6addr[copied];
            copied := copied + 1;
        }

        if copied < 16 {
            buffer[copied] := '\0'; // Null-terminate
        }
    }
}
