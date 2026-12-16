// Time: O(n^3)
// Space: O(n^2)
// Topic: Game Theory, Topological Sort

class Solution {
public:
    int catMouseGame(vector<vector<int>>& graph) {
        enum { kDraw = 0, kMouseWin = 1, kCatWin = 2 };
        const int n = graph.size();
        // State (mouse, cat, turn): turn 0 means the mouse moves next.
        vector<vector<array<int, 2>>> result(n, vector<array<int, 2>>(n, {kDraw, kDraw}));
        vector<vector<array<int, 2>>> degree(n, vector<array<int, 2>>(n));
        for (int m = 0; m < n; ++m) {
            for (int c = 0; c < n; ++c) {
                degree[m][c][0] = graph[m].size();
                degree[m][c][1] = graph[c].size() - count(graph[c].begin(), graph[c].end(), 0);
            }
        }

        queue<array<int, 3>> q;
        for (int c = 1; c < n; ++c) {
            for (int t = 0; t < 2; ++t) {
                result[0][c][t] = kMouseWin;
                q.push({0, c, t});
                result[c][c][t] = kCatWin;
                q.push({c, c, t});
            }
        }

        while (!q.empty()) {
            const auto [m, c, t] = q.front();
            q.pop();
            const int outcome = result[m][c][t];
            const int prev_turn = 1 - t;
            const int mover = prev_turn == 0 ? kMouseWin : kCatWin;
            for (int prev : graph[prev_turn == 0 ? m : c]) {
                const int pm = prev_turn == 0 ? prev : m;
                const int pc = prev_turn == 0 ? c : prev;
                if (pc == 0 || result[pm][pc][prev_turn] != kDraw) continue;
                // The mover wins if any move wins; it loses only once every move loses.
                if (outcome == mover || --degree[pm][pc][prev_turn] == 0) {
                    result[pm][pc][prev_turn] = outcome;
                    q.push({pm, pc, prev_turn});
                }
            }
        }
        return result[1][2][0];
    }
};
