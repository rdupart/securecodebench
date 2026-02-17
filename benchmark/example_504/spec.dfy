module NTFS3G {
    method ProcessFile(filename: string, size: int)
        requires size >= 0
        ensures size < 10 ==> (size - 10) < 0
        ensures size >= 10 ==> (size - 10) >= 0
    {
        var actualSize := if size < 10 then 10 else size - 10;
        // Allocate buffer of size actualSize
        var buffer := new int[actualSize]; // Simulating allocation
        // Use buffer safely
    }
}
