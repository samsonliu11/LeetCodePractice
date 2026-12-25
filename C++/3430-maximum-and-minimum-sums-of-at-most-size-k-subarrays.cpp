// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Combinatorics, Math
class Solution {
public:
    long long minMaxSubarraySum(vector<int>& nums, int k) {
        vector<int> negated(nums);
        for (int& x : negated) x = -x;
        return sumOfMaxima(nums, k) - sumOfMaxima(negated, k);
    }

private:
    static long long sumOfMaxima(const vector<int>& nums, int k) {
        const int n = nums.size();
        vector<int> stack;
        long long total = 0;
        for (int end = 0; end <= n; ++end) {
            while (!stack.empty() && (end == n || nums[stack.back()] < nums[end])) {
                const int at = stack.back();
                stack.pop_back();
                // Starts and ends that keep this element the maximum, none further than k.
                const long long left = min(at - (stack.empty() ? -1 : stack.back()), k), right = min(end - at, k);
                // Drop the pairs that span more than k elements; they form a triangle.
                const long long excess = max(left + right - 1 - k, 0LL);
                total += nums[at] * (left * right - excess * (excess + 1) / 2);
            }
            stack.push_back(end);
        }
        return total;
    }
};
