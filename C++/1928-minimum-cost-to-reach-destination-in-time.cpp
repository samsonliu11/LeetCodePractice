// Time: O(maxTime * (n + E))
// Space: O(maxTime * n)
// Topic: Dynamic Programming, Graph
class Solution {
public:
    int minCost(int maxTime, vector<vector<int>>& edges, vector<int>& passingFees) {
        const int n = passingFees.size();
        constexpr int kUnreachable = INT_MAX / 2;
        // fee[t][v] is the cheapest journey that arrives at v exactly at minute t.
        vector<vector<int>> fee(maxTime + 1, vector<int>(n, kUnreachable));
        fee[0][0] = passingFees[0];
        int best = kUnreachable;
        for (int t = 1; t <= maxTime; ++t) {
            for (const vector<int>& edge : edges) {
                const int u = edge[0], v = edge[1], minutes = edge[2];
                if (minutes > t) continue;
                fee[t][v] = min(fee[t][v], fee[t - minutes][u] + passingFees[v]);
                fee[t][u] = min(fee[t][u], fee[t - minutes][v] + passingFees[u]);
            }
            best = min(best, fee[t][n - 1]);
        }
        return best == kUnreachable ? -1 : best;
    }
};
