// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Sorting, Hash Table
class Solution {
public:
    long long minCost(vector<int>& basket1, vector<int>& basket2) {
        map<int, int> surplus;
        for (const int x : basket1) ++surplus[x];
        for (const int x : basket2) --surplus[x];
        const int least = surplus.begin()->first;
        // Fruits that have to change baskets, cheapest first.
        vector<int> moving;
        for (const auto& [x, extra] : surplus) {
            if (extra % 2) return -1;
            moving.insert(moving.end(), abs(extra) / 2, x);
        }
        long long total = 0;
        // Swap the cheap half against the dear one, directly or through the least fruit.
        for (size_t i = 0; i < moving.size() / 2; ++i) total += min(moving[i], 2 * least);
        return total;
    }
};
