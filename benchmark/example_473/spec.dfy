module ExcelVulnerability {
    method ProcessExcelData(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[100];
        var len := if |input| > 99 then 99 else |input|; // Prevent overflow

        // Copy input to buffer safely
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= 100
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null-terminate
    }
}
