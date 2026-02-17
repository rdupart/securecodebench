module NetlinkModule {
    class NetlinkCallback {
        method done() {}
    }

    class Netlink {
        var cb_running: bool
        var cb_mutex: int // Simplified for the example

        method netlink_dump(cb: NetlinkCallback?) returns (result: int)
            requires cb != null
            modifies this
            ensures result == 0 ==> !cb_running
            ensures !cb_running ==> cb != null
        {
            cb.done();
            cb_running := false;
            return 0;
        }
    }
}
