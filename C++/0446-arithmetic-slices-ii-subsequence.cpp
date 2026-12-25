// Time: O(n^2) expected
// Space: O(n^2)
// Topic: Dynamic Programming, Hash Table
class Solution {
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
        const int n = nums.size();
        // open[i][d]: progressions of two or more terms with step d that end at index i.
        vector<unordered_map<long long, long long>> open(n);
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            open[i].reserve(i);
            for (int j = 0; j < i; ++j) {
                const long long step = static_cast<long long>(nums[i]) - nums[j];
                const auto found = open[j].find(step);
                const long long extended = found == open[j].end() ? 0 : found->second;
                // Appending nums[i] to any of them gives at least three terms.
                total += extended;
                open[i][step] += extended + 1;
            }
        }
        return static_cast<int>(total);
    }
};
