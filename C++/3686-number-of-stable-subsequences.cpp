// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, Counting
class Solution {
public:
    int countStableSubsequences(vector<int>& nums) {
        constexpr int kMod = 1'000'000'007;
        // single[p], twin[p]: subsequences ending in a run of one or two numbers of parity p.
        long long single[2] = {}, twin[2] = {};
        for (const int x : nums) {
            const int p = x % 2;
            twin[p] = (twin[p] + single[p]) % kMod;
            single[p] = (single[p] + 1 + single[!p] + twin[!p]) % kMod;
        }
        return static_cast<int>((single[0] + single[1] + twin[0] + twin[1]) % kMod);
    }
};
