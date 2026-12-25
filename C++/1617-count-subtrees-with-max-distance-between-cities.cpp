// Time: O(2^n * n)
// Space: O(n)
// Topic: Tree, Bitmask, Enumeration
class Solution {
public:
    vector<int> countSubgraphsForEachDiameter(int n, vector<vector<int>>& edges) {
        vector<int> neighbors(n);
        for (const auto& edge : edges) {
            neighbors[edge[0] - 1] |= 1 << (edge[1] - 1);
            neighbors[edge[1] - 1] |= 1 << (edge[0] - 1);
        }
        vector<int> count(n - 1);
        for (int cities = 1; cities < 1 << n; ++cities) {
            // Peeling breadth-first layers returns a last city, the depth and what was reached.
            const auto sweep = [&](int start) {
                int reached = start, layer = start, depth = -1, last = start;
                while (layer) {
                    last = layer & -layer;
                    ++depth;
                    int next = 0;
                    for (; layer; layer &= layer - 1) next |= neighbors[__builtin_ctz(layer)];
                    layer = next & cities & ~reached;
                    reached |= layer;
                }
                return array<int, 3>{last, depth, reached};
            };
            const auto [far, unused, reached] = sweep(cities & -cities);
            (void)unused;
            // In a tree, the farthest city from any start is an end of a longest path.
            if (reached != cities) continue;
            const int diameter = sweep(far)[1];
            if (diameter > 0) ++count[diameter - 1];
        }
        return count;
    }
};
