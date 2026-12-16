// Time: O(n log V)
// Space: O(V)
// Topic: Fenwick Tree

class Solution {
public:
    vector<int> countSmaller(vector<int>& nums) {
        constexpr int kOffset = 10001;
        constexpr int kSize = 20002;
        vector<int> tree(kSize + 1, 0);
        const int n = nums.size();
        vector<int> result(n);
        for (int i = n - 1; i >= 0; --i) {
            const int pos = nums[i] + kOffset;
            int smaller = 0;
            for (int j = pos - 1; j > 0; j -= j & -j) smaller += tree[j];
            result[i] = smaller;
            for (int j = pos; j <= kSize; j += j & -j) ++tree[j];
        }
        return result;
    }
};
