// Time: O(n log n log v) for values up to v
// Space: O(n log n)
// Topic: Number Theory, Sparse Table, Prefix Sum
class Solution {
public:
    int maxValidSplits(vector<int>& nums) {
        const int n = nums.size();
        vector<int> prefix(n + 1), suffix(n + 1);
        for (int i = 0; i < n; ++i) prefix[i + 1] = gcd(prefix[i], nums[i]);
        for (int i = n - 1; i >= 0; --i) suffix[i] = gcd(suffix[i + 1], nums[i]);
        const Reach forward(nums), backward(vector<int>(nums.rbegin(), nums.rend()));
        int best = 0;
        // removed == n keeps every element.
        for (int removed = 0; removed <= n; ++removed) {
            const int whole = removed < n ? gcd(prefix[removed], suffix[removed + 1]) : prefix[n];
            // first, last: where the prefixes have come down to whole, and the suffixes.
            int first = 0, last = n - 1;
            if (removed && prefix[removed] == whole) {
                first = lower_bound(prefix.begin() + 1, prefix.end(), whole, greater<>()) - prefix.begin() - 1;
            } else {
                first = forward.find(removed + 1, prefix[removed], whole);
            }
            if (removed < n && suffix[removed + 1] == whole) {
                last = partition_point(suffix.begin(), suffix.end() - 1, [&](int g) { return g <= whole; }) - suffix.begin() - 1;
            } else if (removed < n) {
                last = n - 1 - backward.find(n - removed, suffix[removed + 1], whole);
            } else {
                last = partition_point(suffix.begin(), suffix.end() - 1, [&](int g) { return g <= whole; }) - suffix.begin() - 1;
            }
            best = max(best, last - first - (first < removed && removed < last));
        }
        return best;
    }

private:
    struct Reach {
        vector<vector<int>> table;

        explicit Reach(vector<int> nums) : table{std::move(nums)} {
            const size_t n = table[0].size();
            for (size_t size = 1; 2 * size <= n; size *= 2) {
                vector<int> row(n - 2 * size + 1);
                for (size_t i = 0; i < row.size(); ++i) row[i] = gcd(table.back()[i], table.back()[i + size]);
                table.push_back(std::move(row));
            }
        }

        // First index from start on where the gcd, beginning with value, becomes goal.
        int find(int start, int value, int goal) const {
            for (int level = table.size() - 1; level >= 0; --level) {
                if (start >= static_cast<int>(table[level].size())) continue;
                const int next = gcd(value, table[level][start]);
                if (next == goal) continue;
                value = next;
                start += 1 << level;
            }
            return start;
        }
    };
};
