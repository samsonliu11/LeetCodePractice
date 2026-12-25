// Time: O(d * n * k) for d <= n^2 / 2 distinct differences
// Space: O(n * k)
// Topic: Dynamic Programming, Sorting, Prefix Sum
class Solution {
public:
    int sumOfPowers(vector<int>& nums, int k) {
        constexpr long long kMod = 1'000'000'007;
        const int n = nums.size();
        sort(nums.begin(), nums.end());
        vector<int> gaps{0};
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) gaps.push_back(nums[i] - nums[j]);
        }
        sort(gaps.begin(), gaps.end());
        gaps.erase(unique(gaps.begin(), gaps.end()), gaps.end());
        // Choices whose neighbouring numbers all differ by at least gap.
        const auto choices = [&](int gap) {
            vector<long long> ways(n + 1, 1);
            for (int size = 0; size < k; ++size) {
                // ways[i]: choices of the current size among the first i numbers.
                vector<long long> next(n + 1);
                for (int i = 0, allowed = 0; i < n; ++i) {
                    while (nums[i] - nums[allowed] >= gap && allowed < i) ++allowed;
                    next[i + 1] = (next[i] + ways[allowed]) % kMod;
                }
                ways.swap(next);
            }
            return ways[n];
        };
        long long total = 0;
        // A choice with least gap g is counted once for every unit up to g.
        for (size_t i = 1; i < gaps.size(); ++i) total += choices(gaps[i]) * (gaps[i] - gaps[i - 1]) % kMod;
        return static_cast<int>(total % kMod);
    }
};
