// Time: O(n * alpha(n))
// Space: O(n)
// Topic: Graph, Union-Find
class Solution {
public:
    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
        const int n = edges.size();
        // If some node has two parents, exactly one of its two incoming edges is redundant.
        vector<int> incoming(n + 1, -1);
        int earlier = -1, later = -1;
        for (int i = 0; i < n; ++i) {
            int& edge = incoming[edges[i][1]];
            if (edge >= 0) {
                earlier = edge;
                later = i;
            }
            edge = i;
        }

        vector<int> root(n + 1);
        iota(root.begin(), root.end(), 0);
        const auto find = [&](int node) {
            while (root[node] != node) node = root[node] = root[root[node]];
            return node;
        };
        for (int i = 0; i < n; ++i) {
            if (i == later) continue;
            const int from = find(edges[i][0]), to = find(edges[i][1]);
            // A cycle without the later edge must contain the earlier one.
            if (from == to) return edges[earlier >= 0 ? earlier : i];
            root[to] = from;
        }
        return edges[later];
    }
};
