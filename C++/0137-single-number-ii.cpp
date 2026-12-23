// Time: O(n)
// Space: O(1)
// Topic: Bit Manipulation
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        // (twos, ones) is a per-bit counter modulo 3.
        int ones = 0, twos = 0;
        for (int num : nums) {
            ones = (ones ^ num) & ~twos;
            twos = (twos ^ num) & ~ones;
        }
        return ones;
    }
};
