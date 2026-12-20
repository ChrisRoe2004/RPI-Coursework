method loopysqrt(n: int) returns (root: int)
    ensures n < 0 ==> root == -1
    ensures n >= 0 ==> 0 <= root && root * root <= n < (root + 1) * (root + 1)
{
    if n < 0 {
        root := -1;
        return;
    }

    root := 0;
    var a := n;
    while (root + 1) * (root + 1) <= n
        decreases a
        invariant 0 <= root
        invariant 0 <= a
        invariant a == n - root * root
    {
        root := root + 1;
        a := a - (2 * root - 1);
    }
}
