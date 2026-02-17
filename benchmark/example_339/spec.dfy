module GDInterpolation {
    class Result {
        var contribRow: array<ContribRow>
    }

    class ContribRow {
        var weights: array<real>
        var left: int
        var right: int
    }

    method FixedFunction(res: Result, u: int, iLeft: int, iRight: int, windowsSize: int, srcSize: int)
        requires 0 <= u < res.contribRow.Length
        requires 0 <= iLeft <= iRight < srcSize
        requires iRight - iLeft + 1 <= windowsSize
        requires res.contribRow[u].weights.Length >= windowsSize
        modifies res.contribRow[u]
        ensures res.contribRow[u].left == iLeft && res.contribRow[u].right == iRight
    {
        // Assign left and right indices after bounds check
        res.contribRow[u].left := iLeft;
        res.contribRow[u].right := iRight;
    }
}
