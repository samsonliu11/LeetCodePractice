// Time: O(n * (n + m) * log n)
// Space: O(n + m)
// Topic: Shortest Path

class Solution {
public:
    vector<int> minCost(int n, vector<int>& prices, vector<vector<int>>& roads) {
        vector<vector<array<long long, 3>>> adj(n);
        for (const auto& r : roads) {
            adj[r[0]].push_back({r[1], r[2], 1LL * r[2] * r[3]});
            adj[r[1]].push_back({r[0], r[2], 1LL * r[2] * r[3]});
        }
        vector<int> ans(n);
        vector<long long> empty(n), loaded(n);
        for (int i = 0; i < n; ++i) {
            // Roads are undirected, so laden j -> i equals a laden search from i.
            const long long cap = prices[i];
            dijkstra(adj, i, 1, cap, empty);
            dijkstra(adj, i, 2, cap, loaded);
            long long best = cap;
            for (int j = 0; j < n; ++j)
                if (empty[j] < cap && loaded[j] < cap) best = min(best, empty[j] + loaded[j] + prices[j]);
            ans[i] = static_cast<int>(best);
        }
        return ans;
    }

private:
    static constexpr long long INF = LLONG_MAX / 4;

    // Distances at or beyond cap can never beat buying locally, so they are not expanded.
    static void dijkstra(const vector<vector<array<long long, 3>>>& adj, int src, int w, long long cap,
                         vector<long long>& dist) {
        fill(dist.begin(), dist.end(), INF);
        using Item = pair<long long, int>;
        priority_queue<Item, vector<Item>, greater<Item>> heap;
        dist[src] = 0;
        heap.push({0, src});
        while (!heap.empty()) {
            auto [d, u] = heap.top();
            heap.pop();
            if (d > dist[u]) continue;
            for (const auto& e : adj[u]) {
                const long long nd = d + e[w];
                if (nd < cap && nd < dist[e[0]]) {
                    dist[e[0]] = nd;
                    heap.push({nd, static_cast<int>(e[0])});
                }
            }
        }
    }
};
