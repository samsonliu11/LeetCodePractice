// Time: O(n log v) for values up to v
// Space: O(1)
// Topic: Greedy, Bit Manipulation, Enumeration
class Solution {
public:
    int minOrAfterOperations(vector<int>& nums, int k) {
        constexpr int kAll = (1 << 30) - 1;
        // cleared: bits that must vanish from every remaining element.
        int cleared = 0;
        for (int bit = 29; bit >= 0; --bit) {
            const int wanted = cleared | 1 << bit;
            int merges = 0, common = kAll;
            for (const int x : nums) {
                common &= x;
                // Close a group as soon as it is free of the wanted bits; a last open one joins its neighbor.
                if (common & wanted) ++merges;
                else common = kAll;
            }
            if (merges <= k) cleared = wanted;
        }
        return kAll ^ cleared;
    }
};
