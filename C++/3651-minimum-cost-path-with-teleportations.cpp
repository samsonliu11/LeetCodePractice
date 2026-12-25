// Time: O(k * (m * n + v)) for values up to v
// Space: O(m * n + v)
// Topic: Dynamic Programming, Matrix, Prefix Sum
class Solution {
public:
    int minCost(vector<vector<int>>& grid, int k) {
        constexpr int kFar = 1'000'000'000;
        const int m = grid.size(), n = grid[0].size();
        int top = 0;
        for (const auto& row : grid) top = max(top, *max_element(row.begin(), row.end()));
        vector<vector<int>> cost(m, vector<int>(n, kFar));
        // landing[v]: least cost of a cell with value v or more, from where v is in reach.
        vector<int> landing(top + 2, kFar);
        cost[0][0] = 0;
        for (int used = 0; used <= k; ++used) {
            for (int r = 0; r < m; ++r) {
                for (int c = 0; c < n; ++c) {
                    int& best = cost[r][c];
                    best = min(best, landing[grid[r][c]]);
                    if (r) best = min(best, cost[r - 1][c] + grid[r][c]);
                    if (c) best = min(best, cost[r][c - 1] + grid[r][c]);
                }
            }
            for (int r = 0; r < m; ++r) {
                for (int c = 0; c < n; ++c) landing[grid[r][c]] = min(landing[grid[r][c]], cost[r][c]);
            }
            for (int value = top; value >= 0; --value) landing[value] = min(landing[value], landing[value + 1]);
        }
        return cost[m - 1][n - 1];
    }
};
