// Time: O(E^2 * alpha(V))
// Space: O(V + E)
// Topic: Minimum Spanning Tree, Union-Find
class Solution {
public:
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        vector<int> order(edges.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return edges[a][2] < edges[b][2]; });

        const int best = spanningWeight(n, edges, order, -1, -1);
        vector<vector<int>> result(2);
        for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
            if (spanningWeight(n, edges, order, id, -1) > best) {
                result[0].push_back(id);
            } else if (spanningWeight(n, edges, order, -1, id) == best) {
                result[1].push_back(id);
            }
        }
        return result;
    }

private:
    // Kruskal weight with one edge excluded or forced; INT_MAX when disconnected.
    static int spanningWeight(int n, const vector<vector<int>>& edges, const vector<int>& order,
                              int excluded, int forced) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        int weight = 0;
        int components = n;
        const auto find = [&](int node) {
            while (parent[node] != node) node = parent[node] = parent[parent[node]];
            return node;
        };
        const auto take = [&](int id) {
            const int a = find(edges[id][0]);
            const int b = find(edges[id][1]);
            if (a == b) return;
            parent[a] = b;
            weight += edges[id][2];
            --components;
        };
        if (forced >= 0) take(forced);
        for (int id : order) {
            if (id != excluded) take(id);
        }
        return components == 1 ? weight : INT_MAX;
    }
};
