// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Counting
class Solution {
public:
    int countSpecialSubsequences(vector<int>& nums) {
        constexpr int kMod = 1'000'000'007;
        // ways[d + 1]: subsequences whose last block consists of d; ways[0] is the empty one.
        array<long long, 4> ways{1, 0, 0, 0};
        for (const int d : nums) {
            // Skip d, extend the block of d, or open it.
            ways[d + 1] = (2 * ways[d + 1] + ways[d]) % kMod;
        }
        return static_cast<int>(ways[3]);
    }
};
