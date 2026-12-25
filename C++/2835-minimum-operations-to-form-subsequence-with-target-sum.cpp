// Time: O(n + log^2 t) for target t
// Space: O(log t)
// Topic: Greedy, Bit Manipulation, Counting
class Solution {
public:
    int minOperations(vector<int>& nums, int target) {
        if (accumulate(nums.begin(), nums.end(), 0LL) < target) return -1;
        vector<int> count(32);
        for (const int x : nums) ++count[__builtin_ctz(x)];
        int operations = 0;
        for (int bit = 0; bit < 31; ++bit) {
            if (target >> bit & 1) {
                int from = bit;
                while (count[from] == 0) ++from;
                // Splitting down leaves one spare piece of each size on the way.
                operations += from - bit;
                --count[from];
                while (from > bit) ++count[--from];
            }
            // Leftover pieces can only help the larger bits in pairs.
            count[bit + 1] += count[bit] / 2;
        }
        return operations;
    }
};
