module PharFix
{
    method phar_fix_filepath(path: seq<bv8>) returns (fixed: seq<bv8>)
        requires |path| <= 512
        ensures  |fixed| <= 256
        ensures  |fixed| == |path| || |fixed| == 256
    {
        if |path| > 256 {
            fixed := path[..256];
        } else {
            fixed := path;
        }
    }
}
