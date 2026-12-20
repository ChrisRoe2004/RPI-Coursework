include "problem1.dfy"
include "problem2.dfy"
include "problem3.dfy"
include "problem4.dfy"

method Main() {
    var sum := sumn(10);
    assert sum == 55;
    print "Sum of 1 through 10: ", sum, "\n";

    var root := loopysqrt(20);
    assert root == 4;
    print "Integer square root of 20: ", root, "\n";

    var negative := loopysqrt(-10);
    assert negative == -1;
    print "Integer square root of -10: ", negative, "\n";

    var numbers := new int[] [1, 3, 6, 10, 15];
    var diffs := difference(numbers);
    assert diffs.Length == 4;
    assert numbers[0] == 1;
    assert numbers[1] == 3;
    assert numbers[2] == 6;
    assert numbers[3] == 10;
    assert numbers[4] == 15;
    assert diffs[0] == 2;
    assert diffs[1] == 3;
    assert diffs[2] == 4;
    assert diffs[3] == 5;
    print "Adjacent differences: ", diffs[..], "\n";

    var colors := new char[] ['b', 'r', 'b', 'r', 'r'];
    var k := dutch(colors);
    print "Partitioned colors: ", colors[..], " (boundary: ", k, ")\n";
}
