module CommandExecution {
    method ExecuteCommand(command: seq<char>)
        requires 0 <= |command| <= 255
        ensures true
    {
        var buffer := new char[256];
        var i := 0;
        while i < |command|
            invariant 0 <= i <= |command|
            invariant i <= 256
            invariant forall j :: 0 <= j < i ==> buffer[j] == command[j]
        {
            buffer[i] := command[i];
            i := i + 1;
        }
    }
}
