module QceRequest {
    method ProcessRequest(input_length: int) returns (output_length: int, result: bool)
        requires input_length >= 0
        ensures result ==> output_length == input_length * 2
        ensures !result ==> output_length == -1
    {
        if input_length > (2147483647 / 2) {
            return -1, false;
        }
        return input_length * 2, true;
    }
}
