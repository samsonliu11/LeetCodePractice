// Time: O(n^3)
// Space: O(n^2)
// Topic: Dynamic Programming, Matrix
class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        const int n = grid.size();
        constexpr int kBlocked = INT_MIN / 2;
        // The return trip is a second forward walk; best[a][b] holds both rows on one antidiagonal.
        vector<vector<int>> best(n, vector<int>(n, kBlocked));
        best[0][0] = grid[0][0];
        for (int step = 1; step <= 2 * n - 2; ++step) {
            const int low = max(0, step - n + 1), high = min(n - 1, step);
            // Descending rows let every predecessor keep its value from the previous antidiagonal.
            for (int a = high; a >= 0; --a) {
                for (int b = high; b >= 0; --b) {
                    if (a < low || b < low || grid[a][step - a] < 0 || grid[b][step - b] < 0) {
                        best[a][b] = kBlocked;
                        continue;
                    }
                    int previous = best[a][b];
                    if (a > 0) previous = max(previous, best[a - 1][b]);
                    if (b > 0) previous = max(previous, best[a][b - 1]);
                    if (a > 0 && b > 0) previous = max(previous, best[a - 1][b - 1]);
                    const int picked = grid[a][step - a] + (a == b ? 0 : grid[b][step - b]);
                    best[a][b] = previous < 0 ? kBlocked : previous + picked;
                }
            }
        }
        return max(0, best[n - 1][n - 1]);
    }
};
