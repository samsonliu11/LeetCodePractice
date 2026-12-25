// Time: O(n)
// Space: O(n)
// Topic: Tree, Topological Sort, Graph
class Solution {
public:
    int collectTheCoins(vector<int>& coins, vector<vector<int>>& edges) {
        const int n = coins.size();
        // The xor of all remaining neighbors names the only neighbor of a leaf.
        vector<int> degree(n), linked(n);
        for (const auto& edge : edges) {
            for (int side : {0, 1}) {
                ++degree[edge[side]];
                linked[edge[side]] ^= edge[1 - side];
            }
        }
        int remaining = edges.size();
        // Removes a leaf and returns its former neighbor.
        const auto cut = [&](int leaf) {
            const int up = linked[leaf];
            degree[leaf] = 0;
            --degree[up];
            linked[up] ^= leaf;
            --remaining;
            return up;
        };
        // Branches without coins never need a visit.
        for (int node = 0; node < n; ++node) {
            for (int leaf = node; degree[leaf] == 1 && !coins[leaf];) leaf = cut(leaf);
        }
        // Coins are collected from two steps away, which saves the two outer layers.
        for (int layer = 0; layer < 2; ++layer) {
            vector<int> leaves;
            for (int node = 0; node < n; ++node) {
                if (degree[node] == 1) leaves.push_back(node);
            }
            for (int leaf : leaves) {
                if (degree[leaf] == 1) cut(leaf);
            }
        }
        return 2 * remaining;
    }
};
