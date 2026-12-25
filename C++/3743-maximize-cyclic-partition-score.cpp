// Time: O(n * k)
// Space: O(k)
// Topic: Dynamic Programming, Greedy, Arrays
class Solution {
public:
    long long maximumScore(vector<int>& nums, int k) {
        const auto top = max_element(nums.begin(), nums.end());
        // Some best partition has a border right before or right after the maximum.
        rotate(nums.begin(), top, nums.end());
        const long long first = best(nums, k);
        rotate(nums.begin(), nums.begin() + 1, nums.end());
        return max(first, best(nums, k));
    }

private:
    // Best sum of at most k disjoint pairs, each worth the difference of its two numbers.
    static long long best(const vector<int>& nums, int k) {
        constexpr long long kFar = -1e18;
        // closed[j]: j pairs done; plus[j], minus[j]: the next pair already has its larger or smaller number.
        vector<long long> closed(k + 1), plus(k + 1, kFar), minus(k + 1, kFar);
        for (const int x : nums) {
            for (int j = k - 1; j >= 0; --j) {
                closed[j + 1] = max({closed[j + 1], plus[j] - x, minus[j] + x});
                plus[j] = max(plus[j], closed[j] + x);
                minus[j] = max(minus[j], closed[j] - x);
            }
        }
        return closed[k];
    }
};
