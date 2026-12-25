// Time: O(m * n^2)
// Space: O(n)
// Topic: Dynamic Programming, Matrix
class Solution {
public:
    int maxConsistentColumns(vector<vector<int>>& grid, int limit) {
        const int n = grid[0].size();
        const auto fits = [&](int a, int b) {
            return all_of(grid.begin(), grid.end(), [&](const auto& row) { return abs(row[a] - row[b]) <= limit; });
        };
        // longest[b]: most columns kept with b as the last one.
        vector<int> longest(n, 1);
        for (int b = 1; b < n; ++b) {
            for (int a = 0; a < b; ++a) {
                if (longest[a] >= longest[b] && fits(a, b)) longest[b] = longest[a] + 1;
            }
        }
        return *max_element(longest.begin(), longest.end());
    }
};
