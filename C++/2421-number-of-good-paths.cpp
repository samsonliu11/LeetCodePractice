// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Union-Find, Sorting
class Solution {
public:
    int numberOfGoodPaths(vector<int>& vals, vector<vector<int>>& edges) {
        const int n = vals.size();
        vector<int> order(edges.size());
        iota(order.begin(), order.end(), 0);
        const auto ceiling = [&](int edge) { return max(vals[edges[edge][0]], vals[edges[edge][1]]); };
        sort(order.begin(), order.end(), [&](int a, int b) { return ceiling(a) < ceiling(b); });

        // Each root carries its component's maximum value and how many nodes attain it.
        vector<int> root(n), highest(vals), attained(n, 1), size(n, 1);
        iota(root.begin(), root.end(), 0);
        const auto find = [&](int node) {
            while (root[node] != node) node = root[node] = root[root[node]];
            return node;
        };
        int paths = n;
        for (int edge : order) {
            int a = find(edges[edge][0]), b = find(edges[edge][1]);
            if (size[a] < size[b]) swap(a, b);
            root[b] = a;
            size[a] += size[b];
            if (highest[a] == highest[b]) {
                // All values so far are at most this maximum, so every cross pair is good.
                paths += attained[a] * attained[b];
                attained[a] += attained[b];
            } else if (highest[a] < highest[b]) {
                highest[a] = highest[b];
                attained[a] = attained[b];
            }
        }
        return paths;
    }
};
