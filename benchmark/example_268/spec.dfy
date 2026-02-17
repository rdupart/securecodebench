module BMPImage {
    class Image {
        var data: array?<int>
        var width: int
        var height: int

        constructor(d: array?<int>, w: int, h: int) 
            requires d != null
            requires w >= 0
            requires h >= 0
            ensures data == d
            ensures width == w
            ensures height == h
        {
            data := d;
            width := w;
            height := h;
        }

        method Free() 
            modifies this
            ensures data == null
        {
            // Ensure that data is not freed twice
            if data != null {
                // Free the data
                data := null;
            }
        }
    }

    method LoadBMP(filename: string) returns (img: Image)
        ensures img.data != null && img.width >= 0 && img.height >= 0
    {
        // Implementation omitted for brevity
        // Assume we load an image with valid dimensions and data
        var dummyData := new int[100];
        img := new Image(dummyData, 100, 100);
    }
}
