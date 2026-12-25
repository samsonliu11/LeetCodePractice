// Time: O(n log v) for values up to v
// Space: O(log v)
// Topic: Linear Basis, Bit Manipulation, Greedy
class Solution {
public:
    int maxXorSubsequences(vector<int>& nums) {
        // Elements in both subsequences cancel, so the result is the XOR of any subset.
        array<int, 30> basis{};
        for (int x : nums) {
            for (int bit = 29; bit >= 0 && x; --bit) {
                if (!(x >> bit & 1)) continue;
                if (!basis[bit]) basis[bit] = x;
                x ^= basis[bit];
            }
        }
        int best = 0;
        for (int bit = 29; bit >= 0; --bit) best = max(best, best ^ basis[bit]);
        return best;
    }
};
