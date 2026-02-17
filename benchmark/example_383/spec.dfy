module RedisVulnerability {
    method getnum(input: string)
        requires |input| > 0
        ensures true // Simplified postcondition
    {
        var num := ParseInt(input);
        if num < 0 || num > 9 {
            return;
        }
        var buffer := new int[10];
        var i := 0;
        while i < num + 1
            invariant 0 <= i <= num + 1
            invariant i <= 10
        {
            buffer[i] := 65; // ASCII value for 'A'
            i := i + 1;
        }
    }

    function ParseInt(input: string): int
        requires |input| > 0
        ensures -1 <= ParseInt(input) <= 9
    {
        if input == "0" then 0
        else if input == "1" then 1
        else if input == "2" then 2
        else if input == "3" then 3
        else if input == "4" then 4
        else if input == "5" then 5
        else if input == "6" then 6
        else if input == "7" then 7
        else if input == "8" then 8
        else if input == "9" then 9
        else -1 // Return -1 for invalid input
    }
}
