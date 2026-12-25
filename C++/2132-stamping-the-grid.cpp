// Time: O(m * n)
// Space: O(m * n)
// Topic: Matrix, Prefix Sum, Greedy
class Solution {
public:
    bool possibleToStamp(vector<vector<int>>& grid, int stampHeight, int stampWidth) {
        const int m = grid.size(), n = grid[0].size(), width = n + 1;
        // Flat rows of n + 1 entries stay fast even for very narrow grids.
        // occupied[r * width + c]: occupied cells above row r and left of column c.
        vector<int> occupied((m + 1) * width), cover((m + 1) * width);
        for (int r = 0; r < m; ++r) {
            for (int c = 0, row = 0; c < n; ++c) {
                row += grid[r][c];
                occupied[(r + 1) * width + c + 1] = occupied[r * width + c + 1] + row;
            }
        }
        // Place every stamp that fits, recorded as corner changes of a coverage count.
        for (int r = 0; r <= m - stampHeight; ++r) {
            const int top = r * width, bottom = (r + stampHeight) * width;
            for (int c = 0, right = stampWidth; right <= n; ++c, ++right) {
                const int inside = occupied[bottom + right] - occupied[top + right] -
                                   occupied[bottom + c] + occupied[top + c];
                if (inside > 0) continue;
                ++cover[top + c];
                --cover[top + right];
                --cover[bottom + c];
                ++cover[bottom + right];
            }
        }
        for (int r = 0; r < m; ++r) {
            for (int c = 0, row = 0; c < n; ++c) {
                // Turn the changes into column sums in place, then sum them along the row.
                if (r > 0) cover[r * width + c] += cover[(r - 1) * width + c];
                row += cover[r * width + c];
                if (grid[r][c] == 0 && row == 0) return false;
            }
        }
        return true;
    }
};
