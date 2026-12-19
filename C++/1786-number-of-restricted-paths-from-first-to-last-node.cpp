// Time: O((n + m) log n)
// Space: O(n + m)
// Topic: Shortest Path, Dynamic Programming

class Solution {
public:
    int countRestrictedPaths(int n, vector<vector<int>>& edges) {
        const int MOD = 1'000'000'007;
        vector<vector<pair<int, int>>> graph(n + 1);
        for (const auto& e : edges) {
            graph[e[0]].push_back({e[1], e[2]});
            graph[e[1]].push_back({e[0], e[2]});
        }
        vector<long long> dist(n + 1, LLONG_MAX);
        dist[n] = 0;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
        heap.push({0, n});
        vector<int> order;
        while (!heap.empty()) {
            auto [d, u] = heap.top();
            heap.pop();
            if (d > dist[u]) continue;
            order.push_back(u);
            for (auto [v, w] : graph[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    heap.push({dist[v], v});
                }
            }
        }
        // Nodes settle in increasing distance, so every smaller-distance neighbor is final first.
        vector<int> ways(n + 1, 0);
        ways[n] = 1;
        for (int u : order) {
            if (u == n) continue;
            for (auto [v, w] : graph[u]) {
                if (dist[v] < dist[u]) ways[u] = (ways[u] + ways[v]) % MOD;
            }
            if (u == 1) break;
        }
        return ways[1];
    }
};
