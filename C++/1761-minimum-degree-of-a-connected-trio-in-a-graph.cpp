// Time: O(n^3)
// Space: O(n^2)
// Topic: Graph, Enumeration
class Solution {
public:
    int minTrioDegree(int n, vector<vector<int>>& edges) {
        vector<vector<char>> linked(n, vector<char>(n));
        vector<int> degree(n);
        for (const auto& edge : edges) {
            const int u = edge[0] - 1, v = edge[1] - 1;
            linked[u][v] = linked[v][u] = 1;
            ++degree[u];
            ++degree[v];
        }
        int best = INT_MAX;
        for (int a = 0; a < n; ++a) {
            for (int b = a + 1; b < n; ++b) {
                if (!linked[a][b]) continue;
                for (int c = b + 1; c < n; ++c) {
                    // The three inner edges are each counted at both of their ends.
                    if (linked[a][c] && linked[b][c]) {
                        best = min(best, degree[a] + degree[b] + degree[c] - 6);
                    }
                }
            }
        }
        return best == INT_MAX ? -1 : best;
    }
};
