module Oktalyzer {
    method fmt_okt_load_song(plen: int) returns (result: int)
        requires 0 <= plen
        requires plen <= 0xFFFF
        ensures result == 0
    {
        result := 0;
    }

    method fmt_okt_load_song_invalid(plen: int) returns (result: int)
        requires plen > 0xFFFF
        ensures result == -1
    {
        result := -1;
    }

    method main() {
        var plen := 0x10000;
        var result := fmt_okt_load_song_invalid(plen);
        assert result == -1; // Expecting an error for invalid plen
    }
}
