module IntegerUnderflowExample {
    method ProcessData(data: int) returns (result: int)
        requires data >= 0
        ensures result >= 0
    {
        var initial: int := 10;
        if data > initial {
            result := initial; // Return initial value if underflow would occur
        } else {
            result := initial - data;
        }
    }

    method Main() {
        var input: int := 15;
        var output := ProcessData(input);
        print output;
    }
}
