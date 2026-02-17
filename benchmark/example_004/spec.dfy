module SambaVulnerability {
    method UploadSharedLibrary(path: seq<char>) returns (success: bool)
        requires |path| <= 1024
        ensures success ==> |path| <= 1024
        ensures !success ==> |path| > 1024
    {
        if |path| > 1024 {
            success := false;
            return;
        }

        var buffer := new char[1025]; // Allocate one extra for null-termination
        var i := 0;
        while i < |path|
            invariant 0 <= i <= |path| // Ensure i is within bounds
            invariant |path| <= 1024 // Ensure path length is within bounds
            invariant forall j :: 0 <= j < i ==> buffer[j] == path[j] // Maintain buffer content
        {
            buffer[i] := path[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null-terminate
        success := true;
    }
}
