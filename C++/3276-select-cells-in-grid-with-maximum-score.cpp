// Time: O(v * 2^m + m * n * 2^m) for values up to v and m rows
// Space: O(2^m)
// Topic: Dynamic Programming, Bitmask, Matrix
class Solution {
public:
    int maxScore(vector<vector<int>>& grid) {
        const int m = grid.size();
        vector<int> rows(101);
        for (int r = 0; r < m; ++r) {
            for (const int x : grid[r]) rows[x] |= 1 << r;
        }
        // best[mask]: largest sum of the values so far placed in rows of mask only.
        vector<int> best(1 << m);
        for (int value = 1; value <= 100; ++value) {
            if (!rows[value]) continue;
            // Larger masks first, so that each value is used once.
            for (int mask = (1 << m) - 1; mask > 0; --mask) {
                for (int free = mask & rows[value]; free; free &= free - 1) {
                    best[mask] = max(best[mask], best[mask ^ (free & -free)] + value);
                }
            }
        }
        return best.back();
    }
};
