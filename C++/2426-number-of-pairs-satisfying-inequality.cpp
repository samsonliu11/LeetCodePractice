// Time: O(n log v) for difference range v
// Space: O(v)
// Topic: Fenwick Tree, Counting
class Solution {
public:
    long long numberOfPairs(vector<int>& nums1, vector<int>& nums2, int diff) {
        // With d = nums1 - nums2 the condition is d[i] <= d[j] + diff, and |d| <= 20000.
        constexpr int shift = 20001, size = 2 * shift;
        vector<int> tree(size + 1);
        long long pairs = 0;
        for (size_t j = 0; j < nums1.size(); ++j) {
            const int d = nums1[j] - nums2[j] + shift;
            for (int i = min(d + diff, size); i > 0; i -= i & -i) pairs += tree[i];
            for (int i = d; i <= size; i += i & -i) ++tree[i];
        }
        return pairs;
    }
};
