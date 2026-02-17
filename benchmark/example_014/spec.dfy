module FileAttachmentVulnerability {
    method ProcessFileAttachment(filename: string, bufferSize: int) returns (result: bool)
        requires filename != ""
        requires bufferSize > 0
        ensures result == true
    {
        var fileContent: seq<int> := ReadFile(filename);
        var buffer: array<int> := new int[bufferSize];
        var bytesRead: int := SafeBufferCopy(fileContent, buffer);
        result := bytesRead <= bufferSize;
    }

    method ReadFile(filename: string) returns (content: seq<int>)
        ensures |content| >= 0
    {
        // Simulated file read operation
        content := [1, 2, 3, 4, 5]; // Example content
    }

    method SafeBufferCopy(src: seq<int>, buffer: array<int>) returns (copied: int)
        requires |src| >= 0
        requires buffer.Length > 0
        ensures 0 <= copied <= buffer.Length
        ensures copied <= |src|
        modifies buffer
    {
        copied := if |src| < buffer.Length then |src| else buffer.Length;
        // Copying elements safely within the buffer size
        var i: int := 0;
        while i < copied
            invariant 0 <= i <= copied
            invariant copied <= buffer.Length
            invariant copied <= |src|
        {
            buffer[i] := src[i];
            i := i + 1;
        }
    }
}
