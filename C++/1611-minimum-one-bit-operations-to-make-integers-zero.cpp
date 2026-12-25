// Time: O(log n)
// Space: O(1)
// Topic: Bit Manipulation, Math
class Solution {
public:
    int minimumOneBitOperations(int n) {
        // The operations walk along the Gray code, so the answer is the position of n in it.
        int steps = 0;
        for (; n > 0; n >>= 1) steps ^= n;
        return steps;
    }
};
