// Time: O(2^n * n)
// Space: O(2^n)
// Topic: Meet in the Middle, Two Pointers, Sorting
class Solution {
public:
    int minimumDifference(vector<int>& nums) {
        const int n = nums.size() / 2;
        const int total = accumulate(nums.begin(), nums.end(), 0);
        auto left = sums_by_count(nums.begin(), n), right = sums_by_count(nums.begin() + n, n);
        int best = INT_MAX;
        for (int taken = 0; taken <= n; ++taken) {
            auto& a = left[taken];
            auto& b = right[n - taken];
            sort(a.begin(), a.end());
            sort(b.begin(), b.end());
            // Move towards a sum of half the total from both ends.
            size_t i = 0, j = b.size();
            while (i < a.size() && j > 0) {
                const int difference = 2 * (a[i] + b[j - 1]) - total;
                best = min(best, abs(difference));
                if (difference < 0) {
                    ++i;
                } else {
                    --j;
                }
            }
        }
        return best;
    }

private:
    // Groups all subset sums of n numbers by the number of elements chosen.
    static vector<vector<int>> sums_by_count(vector<int>::const_iterator nums, int n) {
        vector<int> sum(1 << n);
        vector<vector<int>> groups(n + 1);
        groups[0].push_back(0);
        for (int mask = 1; mask < 1 << n; ++mask) {
            sum[mask] = sum[mask & (mask - 1)] + nums[__builtin_ctz(mask)];
            groups[__builtin_popcount(mask)].push_back(sum[mask]);
        }
        return groups;
    }
};
