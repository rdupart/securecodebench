module MulticastTableModule {
    class MulticastTable {
        var some_field: int

        constructor(some_field: int) {
            this.some_field := some_field;
        }
    }

    class NetBridge {
        var mcast_table: MulticastTable?

        constructor(mcast_table: MulticastTable?) {
            this.mcast_table := mcast_table;
        }

        method br_mdb_ip_get() 
            requires mcast_table != null
            ensures mcast_table.some_field == 0 ==> true
        {
            if mcast_table != null && mcast_table.some_field == 0 {
                // Safe access
            }
        }
    }
}
