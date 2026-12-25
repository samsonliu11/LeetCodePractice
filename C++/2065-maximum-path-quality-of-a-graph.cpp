// Time: O(n + e + 4^(t / d)) for time limit t and shortest edge d
// Space: O(n + e + t / d)
// Topic: Graph, Backtracking
class Solution {
public:
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        vector<vector<pair<int, int>>> graph(values.size());
        for (const auto& edge : edges) {
            graph[edge[0]].push_back({edge[1], edge[2]});
            graph[edge[1]].push_back({edge[0], edge[2]});
        }
        vector<int> visits(values.size());
        int best = 0;
        // At most ten edges of length >= 10 fit into 100 seconds, with four choices each.
        const function<void(int, int, int)> walk = [&](int node, int left, int quality) {
            if (visits[node]++ == 0) quality += values[node];
            if (node == 0) best = max(best, quality);
            for (const auto& [next, time] : graph[node]) {
                if (time <= left) walk(next, left - time, quality);
            }
            --visits[node];
        };
        walk(0, maxTime, 0);
        return best;
    }
};
