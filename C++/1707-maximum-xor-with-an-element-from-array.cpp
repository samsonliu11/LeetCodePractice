// Time: O((n + q * b) * log n) for q queries and b = 30 bits
// Space: O(n)
// Topic: Binary Search, Bit Manipulation, Sorting
class Solution {
public:
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        // In sorted order, the numbers that share their upper bits are contiguous.
        vector<int> sorted(nums);
        sort(sorted.begin(), sorted.end());
        vector<int> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            const int x = query[0];
            auto low = sorted.begin();
            auto high = upper_bound(sorted.begin(), sorted.end(), query[1]);
            if (low == high) {
                answer.push_back(-1);
                continue;
            }
            for (int bit = 29; bit >= 0 && high - low > 1; --bit) {
                const auto ones = partition_point(low, high,
                                                  [bit](int num) { return !(num >> bit & 1); });
                // Prefer the half whose bit differs from x, unless it is empty.
                if (ones == low || ones == high) continue;
                (x >> bit & 1 ? high : low) = ones;
            }
            answer.push_back(*low ^ x);
        }
        return answer;
    }
};
