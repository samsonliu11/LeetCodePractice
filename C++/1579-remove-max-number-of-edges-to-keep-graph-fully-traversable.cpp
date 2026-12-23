// Time: O((V + E) * alpha(V))
// Space: O(V)
// Topic: Graph, Union-Find
class Solution {
public:
    int maxNumEdgesToRemove(int n, vector<vector<int>>& edges) {
        DisjointSet alice(n);
        int kept = 0;
        for (const vector<int>& edge : edges) {
            if (edge[0] == 3) kept += alice.unite(edge[1], edge[2]);
        }
        // Shared edges come first because each one serves both users.
        DisjointSet bob = alice;
        for (const vector<int>& edge : edges) {
            if (edge[0] == 1) kept += alice.unite(edge[1], edge[2]);
            if (edge[0] == 2) kept += bob.unite(edge[1], edge[2]);
        }
        if (alice.components != 1 || bob.components != 1) return -1;
        return static_cast<int>(edges.size()) - kept;
    }

private:
    struct DisjointSet {
        int components;
        vector<int> parent;
        vector<int> size;

        explicit DisjointSet(int n) : components(n), parent(n + 1), size(n + 1, 1) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int node) {
            while (parent[node] != node) node = parent[node] = parent[parent[node]];
            return node;
        }

        bool unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return false;
            if (size[a] < size[b]) swap(a, b);
            parent[b] = a;
            size[a] += size[b];
            --components;
            return true;
        }
    };
};
