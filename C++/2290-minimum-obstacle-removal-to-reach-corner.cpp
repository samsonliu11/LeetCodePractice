// Time: O(m * n)
// Space: O(m * n)
// Topic: Graph, Zero-One BFS
class Solution {
public:
    int minimumObstacles(vector<vector<int>>& grid) {
        const int rows = grid.size(), cols = grid[0].size();
        constexpr int kMoves[5] = {0, 1, 0, -1, 0};
        vector<int> removed(rows * cols, INT_MAX);
        // current holds cells at the present removal count; blocked holds cells costing one more.
        vector<int> current{0}, blocked;
        removed[0] = 0;
        while (!current.empty()) {
            while (!current.empty()) {
                const int cell = current.back();
                current.pop_back();
                const int row = cell / cols, col = cell % cols;
                for (int d = 0; d < 4; ++d) {
                    const int r = row + kMoves[d], c = col + kMoves[d + 1];
                    if (r < 0 || r >= rows || c < 0 || c >= cols) continue;
                    const int next = r * cols + c;
                    // The entry cost belongs to the cell, so its first discovery is optimal.
                    if (removed[next] != INT_MAX) continue;
                    removed[next] = removed[cell] + grid[r][c];
                    (grid[r][c] ? blocked : current).push_back(next);
                }
            }
            swap(current, blocked);
        }
        return removed.back();
    }
};
