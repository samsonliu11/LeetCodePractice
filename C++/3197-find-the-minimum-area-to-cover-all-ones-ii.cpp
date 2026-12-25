// Time: O((m + n)^2 * m * n)
// Space: O(1)
// Topic: Enumeration, Recursion, Matrix
class Solution {
public:
    int minimumSum(vector<vector<int>>& grid) {
        return cover(grid, 0, grid.size(), 0, grid[0].size(), 3);
    }

private:
    static constexpr int kNone = 1'000'000;

    // Least area of count boxes for the ones in rows [top, bottom) and columns [left, right).
    static int cover(const vector<vector<int>>& grid, int top, int bottom, int left, int right, int count) {
        if (count == 1) return box(grid, top, bottom, left, right);
        int best = kNone;
        // Some straight cut always separates disjoint boxes.
        for (int first = 1; first < count; ++first) {
            for (int cut = top + 1; cut < bottom; ++cut) {
                best = min(best, cover(grid, top, cut, left, right, first) +
                                     cover(grid, cut, bottom, left, right, count - first));
            }
            for (int cut = left + 1; cut < right; ++cut) {
                best = min(best, cover(grid, top, bottom, left, cut, first) +
                                     cover(grid, top, bottom, cut, right, count - first));
            }
        }
        return best;
    }

    static int box(const vector<vector<int>>& grid, int top, int bottom, int left, int right) {
        int r1 = bottom, r2 = -1, c1 = right, c2 = -1;
        for (int r = top; r < bottom; ++r) {
            for (int c = left; c < right; ++c) {
                if (!grid[r][c]) continue;
                r1 = min(r1, r);
                r2 = r;
                c1 = min(c1, c);
                c2 = max(c2, c);
            }
        }
        return r2 < 0 ? kNone : (r2 - r1 + 1) * (c2 - c1 + 1);
    }
};
