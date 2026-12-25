// Time: O(n)
// Space: O(1)
// Topic: Sliding Window, Prefix Sum
class Solution {
public:
    long long countSubarrays(vector<int>& nums, long long k) {
        long long total = 0, sum = 0;
        const int n = nums.size();
        for (int start = 0, end = 0; end < n; ++end) {
            sum += nums[end];
            // Shrinking lowers the score, down to zero for an empty window.
            while (sum * (end - start + 1) >= k) sum -= nums[start++];
            total += end - start + 1;
        }
        return total;
    }
};
