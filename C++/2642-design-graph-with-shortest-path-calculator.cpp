// Time: O(n^2) per query, O(1) per edge insertion
// Space: O(n^2)
// Topic: Graph, Dijkstra, Design
class Graph {
public:
    Graph(int n, vector<vector<int>>& edges) : n_(n), cost_(n * n, kFar) {
        for (const vector<int>& edge : edges) addEdge(edge);
    }

    void addEdge(vector<int> edge) { cost_[edge[0] * n_ + edge[1]] = edge[2]; }

    int shortestPath(int node1, int node2) {
        vector<int> distance(n_, kFar);
        vector<char> settled(n_);
        distance[node1] = 0;
        while (true) {
            // A linear scan beats a heap here because the matrix may be dense.
            int node = -1;
            for (int v = 0; v < n_; ++v) {
                if (!settled[v] && (node < 0 || distance[v] < distance[node])) node = v;
            }
            if (node < 0 || distance[node] == kFar) return -1;
            if (node == node2) return distance[node];
            settled[node] = true;
            const int* row = &cost_[node * n_];
            for (int v = 0; v < n_; ++v) distance[v] = min(distance[v], distance[node] + row[v]);
        }
    }

private:
    // Exceeds any simple path (99 * 10^6) and can be doubled safely.
    static constexpr int kFar = 1000000000;
    const int n_;
    vector<int> cost_;
};
