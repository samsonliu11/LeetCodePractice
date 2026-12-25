// Time: O(n^2 + n log v) for values up to v
// Space: O(1)
// Topic: Number Theory, Enumeration, Bit Manipulation
class Solution {
public:
    long long maxGCDScore(vector<int>& nums, int k) {
        const int n = nums.size();
        long long best = 0;
        for (int start = 0; start < n; ++start) {
            // fewest: least number of factors two so far, shared by count elements.
            int common = 0, fewest = INT_MAX, count = 0;
            for (int end = start; end < n; ++end) {
                common = gcd(common, nums[end]);
                const int twos = __builtin_ctz(nums[end]);
                if (twos < fewest) {
                    fewest = twos;
                    count = 0;
                }
                count += twos == fewest;
                // Doubling just these elements doubles the common divisor; no more is possible.
                const long long score = static_cast<long long>(end - start + 1) * common;
                best = max(best, count <= k ? 2 * score : score);
            }
        }
        return best;
    }
};
