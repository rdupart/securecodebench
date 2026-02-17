module JPEGParser {
    predicate ValidImageLength(img_length: int) {
        5 <= img_length <= 100
    }

    method ParseJPEG(data: seq<int>, length: int)
        requires length >= 10
        requires |data| >= length
        ensures true
    {
        var header_size := 10;
        var img_length: int;

        if header_size <= |data| {
            img_length := data[header_size - 1];
        } else {
            return; // Prevent out-of-bounds access
        }

        if ValidImageLength(img_length) {
            img_length := img_length - 5;
            // Safe copy operation would be done here
        }
    }
}
