// Time: O(mn * alpha(mn))
// Space: O(mn)
// Topic: Matrix, Breadth-First Search, Union-Find
class Solution {
public:
    int minimumVisitedCells(vector<vector<int>>& grid) {
        const int m = grid.size(), n = grid[0].size();
        // right[id] and down[id] lead to the nearest unvisited cell at or after id in its line.
        vector<int> right(m * (n + 1)), down((m + 1) * n);
        iota(right.begin(), right.end(), 0);
        iota(down.begin(), down.end(), 0);
        const auto find = [](vector<int>& next, int id) {
            while (next[id] != id) id = next[id] = next[next[id]];
            return id;
        };
        vector<pair<int, int>> frontier{{0, 0}};
        const auto visit = [&](int r, int c, vector<pair<int, int>>& reached) {
            right[r * (n + 1) + c] = r * (n + 1) + c + 1;
            down[c * (m + 1) + r] = c * (m + 1) + r + 1;
            reached.push_back({r, c});
        };
        for (int cells = 1; !frontier.empty(); ++cells) {
            vector<pair<int, int>> reached;
            for (const auto& [r, c] : frontier) {
                if (r == m - 1 && c == n - 1) return cells;
                const int row = r * (n + 1), col = c * (m + 1);
                const int last_c = min(n - 1, c + grid[r][c]), last_r = min(m - 1, r + grid[r][c]);
                // Every cell is linked past once it is seen, so ranges are never rescanned.
                for (int id; (id = find(right, row + c + 1)) <= row + last_c;) {
                    visit(r, id - row, reached);
                }
                for (int id; (id = find(down, col + r + 1)) <= col + last_r;) {
                    visit(id - col, c, reached);
                }
            }
            frontier.swap(reached);
        }
        return -1;
    }
};
