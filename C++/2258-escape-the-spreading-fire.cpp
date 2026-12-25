// Time: O(mn)
// Space: O(mn)
// Topic: Matrix, Breadth-First Search
class Solution {
public:
    int maximumMinutes(vector<vector<int>>& grid) {
        const int m = grid.size(), n = grid[0].size();
        constexpr int never = 1000000000;
        const auto arrivals = [&](vector<pair<int, int>> queue) {
            vector<vector<int>> time(m, vector<int>(n, never));
            for (const auto& [r, c] : queue) time[r][c] = 0;
            for (size_t head = 0; head < queue.size(); ++head) {
                const auto [r, c] = queue[head];
                for (const auto& [y, x] : {pair{r + 1, c}, {r - 1, c}, {r, c + 1}, {r, c - 1}}) {
                    if (y < 0 || y >= m || x < 0 || x >= n) continue;
                    if (grid[y][x] == 2 || time[y][x] != never) continue;
                    time[y][x] = time[r][c] + 1;
                    queue.push_back({y, x});
                }
            }
            return time;
        };
        vector<pair<int, int>> flames;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) flames.push_back({r, c});
            }
        }
        const auto fire = arrivals(flames), person = arrivals({{0, 0}});

        if (person[m - 1][n - 1] == never) return -1;
        if (fire[m - 1][n - 1] == never) return never;
        const int slack = fire[m - 1][n - 1] - person[m - 1][n - 1];
        // Waiting less than the slack keeps the person strictly ahead along a shortest path.
        // Waiting all of it means a tie at the goal, so the fire must not share the last step.
        const auto ahead = [&](int r, int c) { return fire[r][c] - person[r][c] > slack; };
        if (slack >= 0 && (ahead(m - 2, n - 1) || ahead(m - 1, n - 2))) return slack;
        return max(slack - 1, -1);
    }
};
