// Time: O(n log n)
// Space: O(n)
// Topic: Fenwick Tree, Prefix Sum, Counting
class Solution {
public:
    long long countRatioSubarrays(vector<int>& nums, int a, int b) {
        const int n = nums.size();
        // Valid subarrays have sum <= 0 when evens weigh b and odds weigh -a.
        vector<long long> prefix(n + 1);
        for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + (nums[i] % 2 ? -a : b);
        vector<long long> sorted(prefix);
        sort(sorted.begin(), sorted.end());
        vector<int> tree(n + 2);
        long long total = 0;
        for (int i = 0; i <= n; ++i) {
            const int rank = lower_bound(sorted.begin(), sorted.end(), prefix[i]) - sorted.begin();
            int smaller = 0;
            for (int j = rank; j; j &= j - 1) smaller += tree[j];
            total += i - smaller;
            for (int j = rank + 1; j <= n + 1; j += j & -j) ++tree[j];
        }
        return total;
    }
};
