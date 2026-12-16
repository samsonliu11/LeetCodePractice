// Time: O((n + m) log n)
// Space: O(n + m)
// Topic: Shortest Path

class Solution {
public:
    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        vector<vector<pair<int, int>>> forward(n), backward(n);
        for (const auto& e : edges) {
            forward[e[0]].push_back({e[1], e[2]});
            backward[e[1]].push_back({e[0], e[2]});
        }
        const vector<long long> from1 = dijkstra(forward, src1);
        const vector<long long> from2 = dijkstra(forward, src2);
        const vector<long long> to_dest = dijkstra(backward, dest);
        // The optimal subgraph is two paths that merge at some node and share the rest to dest.
        long long best = kInf;
        for (int v = 0; v < n; ++v) {
            if (from1[v] < kInf && from2[v] < kInf && to_dest[v] < kInf) {
                best = min(best, from1[v] + from2[v] + to_dest[v]);
            }
        }
        return best == kInf ? -1 : best;
    }

private:
    static constexpr long long kInf = LLONG_MAX / 4;

    static vector<long long> dijkstra(const vector<vector<pair<int, int>>>& adj, int source) {
        vector<long long> dist(adj.size(), kInf);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
        dist[source] = 0;
        heap.push({0, source});
        while (!heap.empty()) {
            const auto [d, u] = heap.top();
            heap.pop();
            if (d != dist[u]) continue;
            for (const auto& [v, w] : adj[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    heap.push({dist[v], v});
                }
            }
        }
        return dist;
    }
};
