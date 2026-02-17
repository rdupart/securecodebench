module GetStartupDataSpec {
    class StartupData {
        var directory: seq<char>
        var options: seq<char>
        var std_input: seq<char>
    }

    method GetStartupData(pipe: int, sud: StartupData) returns (result: bool)
        requires pipe >= 0
        modifies sud
        ensures result ==> |sud.directory| > 0
        ensures !result ==> |sud.directory| == 0
    {
        if pipe > 0 {
            sud.directory := ['a', 'b', 'c']; // Example assignment
            result := true;
        } else {
            sud.directory := [];
            result := false;
        }
    }
}
