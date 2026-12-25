// Time: O(m * n)
// Space: O(m * n)
// Topic: Dynamic Programming, Topological Sort, Graph, Matrix
class Solution {
public:
    int countPaths(vector<vector<int>>& grid) {
        constexpr int kMod = 1'000'000'007;
        const int m = grid.size(), n = grid[0].size();
        const auto larger = [&](int cell, const auto& visit) {
            const int r = cell / n, c = cell % n, value = grid[r][c];
            if (r && grid[r - 1][c] > value) visit(cell - n);
            if (r + 1 < m && grid[r + 1][c] > value) visit(cell + n);
            if (c && grid[r][c - 1] > value) visit(cell - 1);
            if (c + 1 < n && grid[r][c + 1] > value) visit(cell + 1);
        };
        // waiting[cell]: smaller neighbors not finished yet.
        vector<char> waiting(m * n);
        for (int cell = 0; cell < m * n; ++cell) larger(cell, [&](int next) { ++waiting[next]; });
        vector<int> ready;
        ready.reserve(m * n);
        for (int cell = 0; cell < m * n; ++cell) {
            if (!waiting[cell]) ready.push_back(cell);
        }
        // paths[cell]: increasing paths that end in the cell.
        vector<int> paths(m * n, 1);
        long long total = 0;
        for (size_t i = 0; i < ready.size(); ++i) {
            const int count = paths[ready[i]];
            total += count;
            larger(ready[i], [&](int next) {
                paths[next] = (paths[next] + count) % kMod;
                if (--waiting[next] == 0) ready.push_back(next);
            });
        }
        return static_cast<int>(total % kMod);
    }
};
