// Time: O((n + E) log E)
// Space: O(n + E)
// Topic: Graph, Dijkstra
class Solution {
public:
    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        vector<vector<pair<int, int>>> forward(n), backward(n);
        for (const vector<int>& edge : edges) {
            forward[edge[0]].emplace_back(edge[1], edge[2]);
            backward[edge[1]].emplace_back(edge[0], edge[2]);
        }
        const vector<long long> from1 = distances(forward, src1);
        const vector<long long> from2 = distances(forward, src2);
        const vector<long long> toDest = distances(backward, dest);
        // In an optimal subgraph the two routes merge once and then share a single tail.
        long long best = kFar;
        for (int meet = 0; meet < n; ++meet) best = min(best, from1[meet] + from2[meet] + toDest[meet]);
        return best == kFar ? -1 : best;
    }

private:
    // Three unreachable legs still fit in 64 bits.
    static constexpr long long kFar = LLONG_MAX / 4;

    static vector<long long> distances(const vector<vector<pair<int, int>>>& graph, int source) {
        vector<long long> distance(graph.size(), kFar);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> frontier;
        distance[source] = 0;
        frontier.emplace(0, source);
        while (!frontier.empty()) {
            const auto [d, node] = frontier.top();
            frontier.pop();
            if (d > distance[node]) continue;
            for (const auto& [next, weight] : graph[node]) {
                if (d + weight >= distance[next]) continue;
                distance[next] = d + weight;
                frontier.emplace(distance[next], next);
            }
        }
        return distance;
    }
};
