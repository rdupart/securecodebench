module MeasurementRequest {
    predicate SafeLength(length: int, max_size: int) {
        0 <= length <= max_size
    }

    method ParseMeasurementRequest(data: seq<int>, length: int) returns (buffer: array<int>)
        requires SafeLength(length, 256) && |data| >= length
        ensures buffer.Length == 256
        ensures forall i :: 0 <= i < length ==> buffer[i] == data[i]
    {
        var MAX_MEASUREMENT_REQUEST_SIZE := 256;
        var safeLength := if length > MAX_MEASUREMENT_REQUEST_SIZE then MAX_MEASUREMENT_REQUEST_SIZE else length;

        buffer := new int[MAX_MEASUREMENT_REQUEST_SIZE];

        var i := 0;
        while i < safeLength
            invariant 0 <= i <= safeLength
            invariant buffer.Length == MAX_MEASUREMENT_REQUEST_SIZE
            invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
        {
            buffer[i] := data[i];
            i := i + 1;
        }
    }
}
