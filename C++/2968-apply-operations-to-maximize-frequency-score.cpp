// Time: O(n log n)
// Space: O(n)
// Topic: Sorting, Sliding Window, Prefix Sum, Median
class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, long long k) {
        sort(nums.begin(), nums.end());
        const int n = nums.size();
        vector<long long> sums(n + 1);
        for (int i = 0; i < n; ++i) sums[i + 1] = sums[i] + nums[i];
        int start = 0;
        for (int end = 1; end <= n; ++end) {
            // Moving [start, end) to its median: upper half minus lower half.
            const int half = (end - start) / 2;
            const long long upper = sums[end] - sums[end - half], lower = sums[start + half] - sums[start];
            // Only a longer window would improve the answer, so the size never goes down.
            if (upper - lower > k) ++start;
        }
        return n - start;
    }
};
