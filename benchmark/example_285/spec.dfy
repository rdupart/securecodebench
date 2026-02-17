module PatchApplication {
    predicate IsSafePatch(patchSize: int, oldSize: int) {
        0 <= patchSize <= oldSize
    }

    method ApplyPatch(oldFile: seq<char>, patchFile: seq<char>) returns (result: bool)
        requires |oldFile| > 0 && |patchFile| > 0
        ensures result <==> IsSafePatch(|patchFile|, |oldFile|)
    {
        result := |patchFile| <= |oldFile|;
    }
}
