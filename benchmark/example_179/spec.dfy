module RoamingSecurity {
    method RoamingRead(index: int, connections: array<seq<char>>) returns (result: seq<char>)
        requires 0 <= index < connections.Length
        requires |connections[index]| > 0
        ensures |result| <= 256
    {
        var bufferSize := 256;
        var connectionData := connections[index];
        if |connectionData| <= bufferSize {
            result := connectionData;
        } else {
            result := connectionData[..bufferSize];
        }
    }

    method RoamingWrite(index: int, msg: seq<char>, connections: array<seq<char>>)
        requires 0 <= index < connections.Length
        requires |msg| <= 256
        modifies connections
        ensures connections[index] == msg
    {
        connections[index] := msg;
    }
}
