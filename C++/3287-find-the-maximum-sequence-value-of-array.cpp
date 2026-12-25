// Time: O(n * k * v + n * v^2) for v = 128 values
// Space: O((n + k) * v)
// Topic: Dynamic Programming, Bit Manipulation, Prefix Sum
class Solution {
public:
    int maxValue(vector<int>& nums, int k) {
        const int n = nums.size();
        const auto before = reachable(nums, k);
        auto after = reachable(vector<int>(nums.rbegin(), nums.rend()), k);
        int best = 0;
        for (int split = k; split + k <= n; ++split) {
            const auto &left = before[split], &right = after[n - split];
            for (int x = 1; x < 128; ++x) {
                for (int y = 1; left[x] && y < 128; ++y) {
                    if (right[y]) best = max(best, x ^ y);
                }
            }
        }
        return best;
    }

private:
    // Entry i: OR values of exactly k picks among the first i numbers.
    static vector<bitset<128>> reachable(const vector<int>& nums, int k) {
        vector<bitset<128>> byCount(k + 1), result{byCount[k]};
        byCount[0][0] = true;
        for (const int x : nums) {
            for (int count = k; count > 0; --count) {
                for (int value = 0; value < 128; ++value) {
                    if (byCount[count - 1][value]) byCount[count][value | x] = true;
                }
            }
            result.push_back(byCount[k]);
        }
        return result;
    }
};
