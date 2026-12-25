// Time: O(n * k)
// Space: O(k)
// Topic: Dynamic Programming, Counting
class Solution {
public:
    int countPartitions(vector<int>& nums, int k) {
        constexpr int mod = 1000000007;
        if (accumulate(nums.begin(), nums.end(), 0LL) < 2LL * k) return 0;
        // subsets[s]: choices for the first group with sum s < k.
        vector<int> subsets(k);
        subsets[0] = 1;
        long long all = 1;
        for (int num : nums) {
            all = all * 2 % mod;
            for (int sum = k - 1; sum >= num; --sum) {
                subsets[sum] = (subsets[sum] + subsets[sum - num]) % mod;
            }
        }
        // Both groups cannot be short when the total is at least 2k, so the cases are disjoint.
        const long long bad = accumulate(subsets.begin(), subsets.end(), 0LL) % mod;
        return static_cast<int>((all - 2 * bad % mod + mod) % mod);
    }
};
