module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method HandleRequest(webSiteId: seq<char>) 
        requires |webSiteId| <= 64
        ensures SafeCopy(|webSiteId|, 64)
    {
        var buffer := new char[64];
        var len := |webSiteId|;
        var copied := 0;

        // Copy webSiteId into buffer safely
        while copied < len && copied < 64 
            invariant 0 <= copied <= len
            invariant SafeCopy(copied, 64)
        {
            buffer[copied] := webSiteId[copied];
            copied := copied + 1;
        }
    }
}
