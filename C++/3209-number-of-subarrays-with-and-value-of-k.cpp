// Time: O(n log v) for values up to v
// Space: O(log v)
// Topic: Bit Manipulation, Dynamic Programming, Counting
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int k) {
        // Distinct ANDs of the subarrays ending here, with how many starts give each.
        vector<pair<int, int>> ands;
        long long total = 0;
        for (const int x : nums) {
            ands.emplace_back(x, 0);
            size_t kept = 0;
            for (auto [value, count] : ands) {
                value &= x;
                if (kept && ands[kept - 1].first == value) ands[kept - 1].second += count;
                else ands[kept++] = {value, count};
            }
            ands.resize(kept);
            ++ands.back().second;
            for (const auto& [value, count] : ands) {
                if (value == k) total += count;
            }
        }
        return total;
    }
};
