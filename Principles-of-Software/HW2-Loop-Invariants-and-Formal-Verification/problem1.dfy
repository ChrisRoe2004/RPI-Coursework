method sumn(n: nat) returns (sum: nat)
    ensures sum == n * (n + 1) / 2
{
    var i := 0;
    sum := 0;
    while i < n
        invariant 0 <= i <= n
        invariant sum == i * (i + 1) / 2
    {
        sum := sum + i + 1;
        i := i + 1;
    }
}
