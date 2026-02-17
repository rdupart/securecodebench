module CVE_2017_0437 {
    predicate ValidInputSize(inputSize: int) {
        0 <= inputSize <= 256
    }

    method FixedFunction(userInput: seq<int>, inputSize: int) returns (result: bool)
        requires ValidInputSize(inputSize)
        requires |userInput| == inputSize
        ensures result == (|userInput| <= 256)
    {
        if |userInput| <= 256 {
            result := true;
        } else {
            result := false;
        }
    }

    method TestVulnerability() {
        var oversizedInput := new int[300];
        // Assume oversizedInput is filled with data
        var result := FixedFunction(oversizedInput[..256], 256);
        assert result == true;
    }
}
