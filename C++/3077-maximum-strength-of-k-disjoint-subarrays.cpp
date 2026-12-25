// Time: O(n * k)
// Space: O(k)
// Topic: Dynamic Programming, Prefix Sum
class Solution {
public:
    long long maximumStrength(vector<int>& nums, int k) {
        constexpr long long kNone = LLONG_MIN / 4;
        // By number of subarrays: best value with the last one running on, and with it possibly over.
        vector<long long> open(k + 1, kNone), closed(k + 1, kNone);
        closed[0] = 0;
        for (const int x : nums) {
            for (int j = k; j > 0; --j) {
                const long long weight = j % 2 ? k - j + 1 : j - k - 1;
                open[j] = max(open[j], closed[j - 1]) + weight * x;
                closed[j] = max(closed[j], open[j]);
            }
        }
        return closed[k];
    }
};
