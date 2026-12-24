// Time: O(n log V) for maximum value V
// Space: O(V)
// Topic: Segment Tree, Dynamic Programming
class Solution {
public:
    int lengthOfLIS(vector<int>& nums, int k) {
        const int size = *max_element(nums.begin(), nums.end()) + 1;
        // longest[size + v] is the best subsequence ending with value v.
        vector<int> longest(2 * size);
        for (int num : nums) {
            int best = 0;
            for (int lo = max(0, num - k) + size, hi = num + size; lo < hi; lo /= 2, hi /= 2) {
                if (lo & 1) best = max(best, longest[lo++]);
                if (hi & 1) best = max(best, longest[--hi]);
            }
            for (int node = num + size; node >= 1 && longest[node] <= best; node /= 2) longest[node] = best + 1;
        }
        // The tree is not always a single root for non-powers of two, so scan the leaves.
        return *max_element(longest.begin() + size, longest.end());
    }
};
