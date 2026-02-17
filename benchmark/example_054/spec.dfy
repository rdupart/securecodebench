module DirFileProcessing {
    method ReadOffsetFromFile(filename: string) returns (offset: int)
        requires filename != ""
        ensures offset >= 0
    {
        // Simulate reading an offset from a file
        // For demonstration purposes, we assume a fixed offset
        offset := 512; // A safe default value for verification
    }

    method IsValidOffset(offset: int) returns (valid: bool)
        ensures valid == (offset < 1024)
    {
        valid := offset < 1024;
    }

    method ProcessDirFile(filename: string) returns (result: bool)
        requires filename != ""
        ensures result == true || result == false
    {
        var offset: int := ReadOffsetFromFile(filename);
        result := IsValidOffset(offset);
    }
}
