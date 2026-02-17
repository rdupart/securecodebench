module ImageProcessing {
    class ImageComponent {
        var data: seq<int>
        var width: int
        var height: int

        constructor(d: seq<int>, w: int, h: int) {
            data := d;
            width := w;
            height := h;
        }
    }

    class Image {
        var num_components: int
        var comps: seq<ImageComponent>

        constructor(n: int, c: seq<ImageComponent>) 
            requires n == |c|
        {
            num_components := n;
            comps := c;
        }

        method imagetopnm()
            requires num_components == |comps|
            ensures true
        {
            var i := 0;
            while (i < num_components)
                decreases num_components - i
                invariant 0 <= i <= num_components
            {
                if |comps[i].data| == 0 {
                    // Handle empty data case
                    i := i + 1;
                    continue;
                }
                // Process image data
                i := i + 1;
            }
        }
    }
}
