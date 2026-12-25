// Time: O(n log v * log n) for values up to v
// Space: O(n)
// Topic: Monotonic Stack, Bit Manipulation, Binary Search
class Solution {
public:
    long long countConsistent(vector<int>& nums) {
        const int n = nums.size();
        // Runs of starts with equal AND up to the current end: value and first start.
        vector<pair<int, int>> runs;
        // Indices of suffix minima, values rising.
        vector<int> stack;
        long long total = 0;
        for (int end = 0; end < n; ++end) {
            runs.emplace_back(nums[end], end);
            size_t kept = 0;
            for (auto [value, start] : runs) {
                value &= nums[end];
                if (!kept || runs[kept - 1].first != value) runs[kept++] = {value, start};
            }
            runs.resize(kept);
            while (!stack.empty() && nums[stack.back()] >= nums[end]) stack.pop_back();
            stack.push_back(end);
            for (size_t i = 0; i < kept; ++i) {
                const auto [value, start] = runs[i];
                const int stop = i + 1 < kept ? runs[i + 1].second : end + 1;
                // The minimum is at least the AND; it equals it up to the last element not above it.
                const auto above = upper_bound(stack.begin(), stack.end(), value, [&](int v, int j) { return v < nums[j]; });
                if (above != stack.begin()) total += max(min(stop, *prev(above) + 1) - start, 0);
            }
        }
        return total;
    }
};
