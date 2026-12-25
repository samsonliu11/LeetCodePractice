// Time: O(n log n)
// Space: O(n)
// Topic: Fenwick Tree, Sliding Window, Sorting
class Solution {
public:
    long long minInversionCount(vector<int>& nums, int k) {
        const int n = nums.size();
        vector<int> values(nums);
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        // Fenwick tree over ranks from 1 with the numbers inside the window.
        const int size = values.size();
        vector<int> tree(size + 1), rank(n);
        const auto change = [&](int i, int amount) {
            for (; i <= size; i += i & -i) tree[i] += amount;
        };
        const auto upTo = [&](int i) {
            int sum = 0;
            for (; i; i &= i - 1) sum += tree[i];
            return sum;
        };
        long long inversions = 0, best = LLONG_MAX;
        for (int i = 0; i < n; ++i) {
            rank[i] = lower_bound(values.begin(), values.end(), nums[i]) - values.begin() + 1;
            if (i >= k) {
                // The first number of the window was in inversions with all smaller ones.
                change(rank[i - k], -1);
                inversions -= upTo(rank[i - k] - 1);
            }
            inversions += min(i, k - 1) - upTo(rank[i]);
            change(rank[i], 1);
            if (i >= k - 1) best = min(best, inversions);
        }
        return best;
    }
};
