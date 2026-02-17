module WifiCommand {

    method ProcessWifiCommand(cmd_id: int, data: array<int>)
        requires 0 <= cmd_id <= 256
        requires data.Length == 256
        ensures true
    {
        if 0 < cmd_id <= 256 {
            var buffer := new int[cmd_id];
            // Safe to copy data
            for i := 0 to cmd_id - 1
                invariant 0 <= i < cmd_id
                invariant buffer.Length == cmd_id
                invariant data.Length == 256
            {
                buffer[i] := data[i];
            }
        }
    }
}
