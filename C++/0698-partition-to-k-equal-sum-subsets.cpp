// Time: O(n * 2^n)
// Space: O(2^n)
// Topic: Bitmask DP

class Solution {
public:
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        const int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % k) return false;
        const int target = total / k;
        if (*max_element(nums.begin(), nums.end()) > target) return false;
        const int n = nums.size();
        // fill[mask] is the sum on the bucket being filled; completed buckets reset it to 0.
        vector<int> fill(1 << n, -1);
        fill[0] = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (fill[mask] < 0) continue;
            for (int i = 0; i < n; ++i) {
                const int next = mask | (1 << i);
                if (next == mask || fill[next] >= 0 || fill[mask] + nums[i] > target) continue;
                fill[next] = (fill[mask] + nums[i]) % target;
            }
        }
        return fill[(1 << n) - 1] == 0;
    }
};
