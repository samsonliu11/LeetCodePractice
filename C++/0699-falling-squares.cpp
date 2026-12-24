// Time: O(n log n)
// Space: O(n)
// Topic: Ordered Map, Intervals
class Solution {
public:
    vector<int> fallingSquares(vector<vector<int>>& positions) {
        // Each key starts a segment of constant height that extends to the next key.
        map<int, int> skyline{{0, 0}};
        const auto split = [&](int x) {
            const auto after = skyline.upper_bound(x);
            return skyline.emplace_hint(after, x, prev(after)->second);
        };
        vector<int> tallest;
        tallest.reserve(positions.size());
        int highest = 0;
        for (const vector<int>& square : positions) {
            const int left = square[0], side = square[1];
            const auto first = split(left), last = split(left + side);
            int base = 0;
            for (auto it = first; it != last; ++it) base = max(base, it->second);
            // Every drop adds at most two keys, so the erasures are amortized.
            skyline.erase(next(first), last);
            first->second = base + side;
            highest = max(highest, base + side);
            tallest.push_back(highest);
        }
        return tallest;
    }
};
