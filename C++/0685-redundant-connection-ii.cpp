// Time: O(n * alpha(n))
// Space: O(n)
// Topic: Union Find

class Solution {
public:
    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
        const int n = edges.size();
        vector<int> parent(n + 1, 0);
        int first = -1, second = -1;
        for (int i = 0; i < n; ++i) {
            const int v = edges[i][1];
            if (parent[v]) {
                first = parent[v] - 1;
                second = i;
            } else {
                parent[v] = i + 1;
            }
        }

        vector<int> root(n + 1);
        iota(root.begin(), root.end(), 0);
        auto find = [&](int x) {
            while (root[x] != x) x = root[x] = root[root[x]];
            return x;
        };
        for (int i = 0; i < n; ++i) {
            if (i == second) continue;
            const int a = find(edges[i][0]), b = find(edges[i][1]);
            if (a == b) {
                // Cycle without the later in-edge: blame the earlier in-edge, else this edge.
                return first == -1 ? edges[i] : edges[first];
            }
            root[b] = a;
        }
        return edges[second];
    }
};
