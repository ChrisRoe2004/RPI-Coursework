method dutch(arr: array?<char>) returns (k: int)
    requires arr != null && arr.Length > 0
    requires forall i :: 0 <= i < arr.Length ==> arr[i] == 'r' || arr[i] == 'b'
    modifies arr
    ensures 0 <= k <= arr.Length
    ensures forall i :: 0 <= i < k ==> arr[i] == 'r'
    ensures forall j :: k <= j < arr.Length ==> arr[j] == 'b'
    ensures multiset(arr[..]) == multiset(old(arr[..]))
{
    var i := 0;
    var j := arr.Length - 1;

    while i <= j
        invariant 0 <= i <= j + 1 <= arr.Length
        invariant forall a :: 0 <= a < i ==> arr[a] == 'r'
        invariant forall b :: j < b < arr.Length ==> arr[b] == 'b'
        invariant forall a :: 0 <= a < arr.Length ==> arr[a] == 'r' || arr[a] == 'b'
        invariant multiset(arr[..]) == multiset(old(arr[..]))
        decreases j - i + 1
    {
        if arr[i] == 'r' {
            i := i + 1;
        } else if arr[j] == 'b' {
            j := j - 1;
        } else {
            Swap(arr, i, j);
            i := i + 1;
            j := j - 1;
        }
    }

    k := i;
}

method Swap(arr: array<char>, i: int, j: int)
    modifies arr
    requires 0 <= i < arr.Length && 0 <= j < arr.Length
    ensures arr[i] == old(arr[j]) && arr[j] == old(arr[i])
    ensures forall k :: 0 <= k < arr.Length && k != i && k != j ==> arr[k] == old(arr[k])
    ensures multiset(arr[..]) == multiset(old(arr[..]))
{
    var temp := arr[i];
    arr[i] := arr[j];
    arr[j] := temp;
}
