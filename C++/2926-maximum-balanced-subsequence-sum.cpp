// Time: O(n log n)
// Space: O(n)
// Topic: Fenwick Tree, Dynamic Programming
class Solution {
public:
    long long maxBalancedSubsequenceSum(vector<int>& nums) {
        const int n = nums.size();
        const int highest = *max_element(nums.begin(), nums.end());
        // The best nonpositive answer is a single element.
        if (highest <= 0) return highest;

        // i may precede j iff nums[i] - i <= nums[j] - j.
        vector<int> keys(n);
        for (int i = 0; i < n; ++i) keys[i] = nums[i] - i;
        sort(keys.begin(), keys.end());
        // Fenwick tree of prefix maxima over subsequence sums, indexed by key rank.
        vector<long long> best(n + 1);
        for (int i = 0; i < n; ++i) {
            if (nums[i] <= 0) continue;
            const int rank = static_cast<int>(
                lower_bound(keys.begin(), keys.end(), nums[i] - i) - keys.begin()) + 1;
            long long sum = 0;
            for (int r = rank; r > 0; r -= r & -r) sum = max(sum, best[r]);
            sum += nums[i];
            for (int r = rank; r <= n; r += r & -r) best[r] = max(best[r], sum);
        }
        return *max_element(best.begin(), best.end());
    }
};
