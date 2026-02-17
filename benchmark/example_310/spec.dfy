module ProcessData {
    method ProcessData(user_input: int)
        requires user_input >= 0
        ensures user_input <= 100 ==> true
    {
        var buffer_size := 100;
        if user_input > buffer_size {
            print "Data length exceeds buffer size";
            return;
        }

        var buffer := new int[buffer_size];
        var i := 0;

        while i < user_input
            invariant 0 <= i <= user_input
            invariant user_input <= buffer_size
        {
            buffer[i] := i;
            i := i + 1;
        }
    }
}
