// Time: O(n)
// Space: O(k)
// Topic: Dynamic Programming, Monotonic Queue, Sliding Window
class Solution {
public:
    int constrainedSubsetSum(vector<int>& nums, int k) {
        // Index and best sum ending there, falling sums only; all within reach of the next element.
        deque<pair<int, int>> window;
        int best = INT_MIN;
        const int n = nums.size();
        for (int i = 0; i < n; ++i) {
            if (!window.empty() && window.front().first < i - k) window.pop_front();
            const int sum = nums[i] + (window.empty() ? 0 : window.front().second);
            best = max(best, sum);
            // A sum that is not positive is never worth extending.
            if (sum <= 0) continue;
            while (!window.empty() && window.back().second <= sum) window.pop_back();
            window.emplace_back(i, sum);
        }
        return best;
    }
};
