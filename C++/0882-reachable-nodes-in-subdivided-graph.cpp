// Time: O(e log e) for e edges
// Space: O(n + e)
// Topic: Graph, Dijkstra, Heap
class Solution {
public:
    int reachableNodes(vector<vector<int>>& edges, int maxMoves, int n) {
        vector<vector<pair<int, int>>> graph(n);
        for (const auto& edge : edges) {
            graph[edge[0]].push_back({edge[1], edge[2] + 1});
            graph[edge[1]].push_back({edge[0], edge[2] + 1});
        }

        // left[v]: most moves that can remain on arrival at v, or -1 if out of reach.
        vector<int> left(n, -1);
        priority_queue<pair<int, int>> heap;
        left[0] = maxMoves;
        heap.push({maxMoves, 0});
        while (!heap.empty()) {
            const auto [moves, node] = heap.top();
            heap.pop();
            if (moves < left[node]) continue;
            for (const auto& [next, cost] : graph[node]) {
                if (moves - cost > left[next]) {
                    left[next] = moves - cost;
                    heap.push({left[next], next});
                }
            }
        }

        int reached = n - static_cast<int>(count(left.begin(), left.end(), -1));
        for (const auto& edge : edges) {
            // Each end covers a stretch of the chain; clamping first avoids overflow and overlap.
            const int from_u = min(max(left[edge[0]], 0), edge[2]);
            const int from_v = min(max(left[edge[1]], 0), edge[2]);
            reached += min(from_u + from_v, edge[2]);
        }
        return reached;
    }
};
