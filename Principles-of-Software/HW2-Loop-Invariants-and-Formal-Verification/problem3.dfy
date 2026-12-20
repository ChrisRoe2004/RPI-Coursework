method difference(arr: array?<int>) returns (diffs: array<int>)
    requires arr != null && arr.Length > 0
    ensures fresh(diffs)
    ensures diffs.Length == arr.Length - 1
    ensures forall k :: 0 <= k < diffs.Length ==> diffs[k] == arr[k + 1] - arr[k]
{
    var a := 0;
    diffs := new int[arr.Length - 1];
    while a < arr.Length - 1
        invariant 0 <= a <= arr.Length - 1 &&
                   diffs.Length == arr.Length - 1 &&
                   forall k :: 0 <= k < a ==> diffs[k] == arr[k + 1] - arr[k]
        decreases arr.Length - a
    {
        diffs[a] := arr[a + 1] - arr[a];
        a := a + 1;
    }
}
