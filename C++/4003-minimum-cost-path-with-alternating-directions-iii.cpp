// Time: O(m * n * log(m * n))
// Space: O(m * n)
// Topic: Dijkstra, Matrix, Shortest Path
class Solution {
public:
    long long minCost(int m, int n, vector<vector<int>>& penalty) {
        // State 2 * cell + p: p = 0 before an odd action (right/down), 1 before an even one.
        const int cells = m * n;
        vector<long long> best(2 * cells, LLONG_MAX);
        using Item = pair<long long, int>;
        priority_queue<Item, vector<Item>, greater<>> pending;
        best[0] = 1;
        pending.emplace(1, 0);
        while (true) {
            const Item top = pending.top();
            const long long cost = top.first;
            const int state = top.second;
            pending.pop();
            if (cost > best[state]) continue;
            const int cell = state / 2, parity = state % 2, r = cell / n, c = cell % n;
            if (cell == cells - 1) return cost;
            const long long fine = penalty[r][c];
            const auto reach = [&](int row, int col, long long paid) {
                const int next = 2 * (row * n + col) + 1 - parity;
                if (paid >= best[next]) return;
                best[next] = paid;
                pending.emplace(paid, next);
            };
            const auto enter = [&](int row, int col, int allowed) {
                if (row < 0 || row >= m || col < 0 || col >= n) return;
                reach(row, col, cost + (row + 1LL) * (col + 1) + (allowed == parity ? 0 : fine));
            };
            enter(r, c + 1, 0);
            enter(r + 1, c, 0);
            enter(r, c - 1, 1);
            enter(r - 1, c, 1);
            reach(r, c, cost + fine);
        }
    }
};
