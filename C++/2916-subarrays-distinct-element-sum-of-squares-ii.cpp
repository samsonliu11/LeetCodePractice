// Time: O(n log n)
// Space: O(n + V) for maximum value V
// Topic: Fenwick Tree, Counting
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        constexpr long long kMod = 1000000007;
        const int n = nums.size();
        // Range-add, range-sum tree over distinct[l], the distinct count of nums[l..r].
        vector<long long> slope(n + 2), offset(n + 2);
        const auto add = [&](int from, long long delta) {
            for (int i = from; i <= n; i += i & -i) {
                slope[i] += delta;
                offset[i] += delta * (from - 1);
            }
        };
        const auto prefix = [&](int to) {
            long long slopes = 0, offsets = 0;
            for (int i = to; i > 0; i -= i & -i) {
                slopes += slope[i];
                offsets += offset[i];
            }
            return slopes * to - offsets;
        };

        vector<int> last(*max_element(nums.begin(), nums.end()) + 1);
        long long squares = 0, total = 0;
        for (int r = 1; r <= n; ++r) {
            const int previous = exchange(last[nums[r - 1]], r);
            // Raising x to x + 1 on (previous, r] adds 2x + 1 to each square.
            squares = (squares + 2 * (prefix(r) - prefix(previous)) + r - previous) % kMod;
            add(previous + 1, 1);
            add(r + 1, -1);
            total = (total + squares) % kMod;
        }
        return static_cast<int>(total);
    }
};
