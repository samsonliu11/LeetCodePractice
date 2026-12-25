// Time: O(n * s * v) for target s and v distinct reachable values per element
// Space: O(s + v)
// Topic: Dynamic Programming, Knapsack, Bit Manipulation
class Solution {
public:
    int minOperations(vector<int>& nums, int sum) {
        constexpr int kFar = 1e9;
        vector<int> least(sum + 1, kFar);
        least[0] = 0;
        for (const int x : nums) {
            // Halving after doubling undoes it, so only halve first and double later.
            unordered_map<int, int> price;
            for (int halvings = 0; x >> halvings; ++halvings) {
                for (int doublings = 0; (x >> halvings) << doublings <= sum; ++doublings) {
                    const auto [entry, fresh] = price.emplace((x >> halvings) << doublings, halvings + doublings);
                    if (!fresh) entry->second = min(entry->second, halvings + doublings);
                }
            }
            auto next = least;
            for (const auto& [value, operations] : price) {
                for (int total = value; total <= sum; ++total) {
                    next[total] = min(next[total], least[total - value] + operations);
                }
            }
            least.swap(next);
        }
        return least[sum] >= kFar ? -1 : least[sum];
    }
};
